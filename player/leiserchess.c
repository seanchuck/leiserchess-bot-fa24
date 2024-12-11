// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#include <ctype.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define __STDC_FORMAT_MACROS
#include <inttypes.h>

#if PARALLEL
#include <cilk/cilk.h>
#endif

#include "end_game.h"
#include "eval.h"
#include "fen.h"
#include "lookup.h"
#include "move_gen.h"
#include "options.h"
#include "search.h"
#include "tbassert.h"
#include "tt.h"
#include "util.h"
#include "zob.h"

char VERSION[] = "1060";

#define max(a, b)           \
  ({                        \
    __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a > _b ? _a : _b;      \
  })

#define INF_TIME 99999999999.0
#define INF_DEPTH 999  // if user does not specify a depth, use 999

// if the time remain is less than this fraction, dont start the next search
// iteration
#define RATIO_FOR_TIMEOUT 0.5

// -----------------------------------------------------------------------------
// file I/O
// -----------------------------------------------------------------------------

static FILE* OUT;
static FILE* IN;

// -----------------------------------------------------------------------------
// Printing helpers
// -----------------------------------------------------------------------------

void lower_case(char* s) {
  int i;
  int c = strlen(s);

  for (i = 0; i < c; i++) {
    s[i] = tolower(s[i]);
  }

  return;
}

// Returns victims or NO_VICTIMS if no victims or -1 if illegal move
// makes the move described by 'mvstring'
victims_t make_from_string(position_t* old, position_t* p,
                           const char* mvstring) {
  sortable_move_t lst[MAX_NUM_MOVES];
  move_t mv = NULL_MOVE;
  // make copy so that mvstring can be a constant
  char string[MAX_CHARS_IN_MOVE];
  int move_count = generate_all(old, lst);

  snprintf(string, MAX_CHARS_IN_MOVE, "%s", mvstring);
  lower_case(string);

  for (int i = 0; i < move_count; i++) {
    char buf[MAX_CHARS_IN_MOVE];
    move_to_str(get_move(lst[i]), buf, MAX_CHARS_IN_MOVE);
    lower_case(buf);

    if (strcmp(buf, string) == 0) {
      mv = get_move(lst[i]);
      break;
    }
  }
  if (move_eq(mv, NULL_MOVE)) {
    return ILLEGAL();
  } else {
    execute_turn(old, p, mv, true);
    return p->victims;
  }
}

typedef enum {
  NONWHITESPACE_STARTS,  // next nonwhitespace starts token
  WHITESPACE_ENDS,       // next whitespace ends token
  QUOTE_ENDS             // next double-quote ends token
} parse_state_t;

// -----------------------------------------------------------------------------
// UCI search (top level scout search call)
// -----------------------------------------------------------------------------

static move_t bestMoveSoFar;
static char theMove[MAX_CHARS_IN_MOVE];

static pthread_mutex_t entry_mutex;
static uint64_t node_count_serial;  // TODO: chagne to __thread?

typedef struct {
  position_t* p;
  int depth;
  double tme;
  score_t top_score;
  move_t* subpv;
} entry_point_args;

typedef struct {
  const char* lookup_best_move;
  move_t bestMoveSoFar;  // local ersion
} entry_point_ret;

typedef struct {
  // useful stuff is 32 bytes
  entry_point_args* args;
  entry_point_ret* ret;
  uint64_t pad0;
  uint64_t pad1;
  uint64_t pad2;
  uint64_t pad3;
  uint64_t pad4;
  uint64_t pad5;
  // position_t* p;
  // score_t top_score;

  // 64 byte padding to avoid false sharing
  // uint64_t pad[12];
} worker_info_t;

// - -- - -- -- - -- --
#define NUM_THREADS 8
static worker_info_t worker_infos[NUM_THREADS];
pthread_t threads[NUM_THREADS];
// - -- -- - -- -- -

// Returns the `best_move` if found starting from a
// given position `p`. Otherwise returns NULL
const char* try_lookup_table(position_t* p) {
  const char* best_move = NULL;

  move_t moves[OPEN_BOOK_DEPTH] = {NULL_MOVE};
  char move_list[OPEN_BOOK_DEPTH * 10] = {0};

  // Extract history from `p`
  position_t* current_move = p;
  for (int move_index = p->ply; move_index > 0; move_index--) {
    move_t tail = current_move->last_move;
    moves[move_index - 1] = tail;
    current_move = current_move->history;
  }

  // Convert to human readable index. Ie: "move1move2move3"
  for (int move_index = 0; move_index < p->ply; move_index++) {
    char hr_move[10];
    move_to_str(moves[move_index], hr_move, 10);
    strcat(move_list, hr_move);
  }

  // Search the table for this index
  const char** table = lookup_tables[p->ply];
  int table_size = lookup_sizes[p->ply];
  for (int i = 0; i < table_size; i += 2) {
    if (strcmp(move_list, table[i]) == 0) {
      best_move = table[i + 1];

      // wow, such speed, such depth!
      fprintf(
          OUT,
          "info depth +inf move_no 1 time (microsec) 0 nodes +inf nps +inf\n");

      // This unlock will allow the main thread lock/unlock in
      // UCIBeginSearch to proceed
      pthread_mutex_unlock(&entry_mutex);
      break;
    }
  }

  return best_move;
}

void entry_point(entry_point_args* args, entry_point_ret* ret) {
  move_t subpv[MAX_PLY_IN_SEARCH];

  int depth = args->depth;
  position_t* p = args->p;
  double tme = args->tme;

  double et = 0.0;

  // start time of search
  init_abort_timer(tme);

  init_best_move_history();
  tt_age_hashtable();

  init_tics();

  // Try using the move lookup table if our ply is less than the depth of the
  // table
  if (p->ply < OPEN_BOOK_DEPTH && USE_OB) {
    const char* lookup_best_move = try_lookup_table(p);

// A best move from the lookup table was found. Return immediately!
#if !NOTABLE
    if (lookup_best_move) {
      ret->lookup_best_move = lookup_best_move;
      return;
    }
#endif
  }

  // score_t searchRoot(position_t* p, score_t alpha, score_t beta, int depth,
  //                  int ply, move_t* pv, uint64_t* node_count_serial, score_t
  //                  *top_score, int process, FILE* OUT) {

  // Iterative deepening
  for (int d = 1; d <= depth; d++) {
    reset_abort();

    // Unleash wrath!
    uint64_t node_count = 0;
    searchRoot(p, -INF, INF, d, 0, args->subpv, &node_count, &(args->top_score),
               0, OUT);

    et = elapsed_time();
    bestMoveSoFar = subpv[0];

    if (!should_abort()) {
      // print something?
    } else {
      break;
    }

    // don't start iteration that you cannot complete
    if (et > tme * RATIO_FOR_TIMEOUT) {
      break;
    }
  }
  // printf("depeened\n");

  // This unlock will allow the main thread lock/unlock in UCIBeginSearch to
  // proceed
  pthread_mutex_unlock(&entry_mutex);

  return;
}

// void entry_point(entry_point_args* args, entry_point_ret* ret) {
//   move_t subpv[MAX_PLY_IN_SEARCH];
//   args->subpv = subpv;

//   int depth = args->depth;
//   position_t* p = args->p;
//   double tme = args->tme;
//   // -- --- --
//   score_t *top_score = &(args->top_score);
//   // int thread_num = args->thread_num;
//   // - -- - -- -- -- -

//   double et = 0.0;

//   // start time of search
//   init_abort_timer(tme);

//   init_best_move_history();
//   tt_age_hashtable();

//   init_tics();

//   // Try using the move lookup table if our ply is less than the depth of the
//   // table
//   if (p->ply < OPEN_BOOK_DEPTH && USE_OB) {
//     const char* lookup_best_move = try_lookup_table(p);

//     // A best move from the lookup table was found. Return immediately!
//     #if !NOTABLE
//       if (lookup_best_move) {
//         ret->lookup_best_move = lookup_best_move;
//         return;
//       }
//     #endif
//   }

//   // Iterative deepening
//   for (int d = 1; d <= depth; d++) {
//     reset_abort();

//     // Unleash wrath!
//     searchRoot(p, -INF, INF, d, 0, subpv, &node_count_serial, top_score, 0,
//     OUT);

//     et = elapsed_time();
//     bestMoveSoFar = subpv[0];

//     if (!should_abort()) {
//       // print something?
//     } else {
//       break;
//     }

//     // don't start iteration that you cannot complete
//     if (et > tme * RATIO_FOR_TIMEOUT) {
//       break;
//     }
//   }

//   // This unlock will allow the main thread lock/unlock in UCIBeginSearch to
//   // proceed
//   pthread_mutex_unlock(&entry_mutex);

//   return;
// }

// Thread wrapper function
// Stores values into the worker itself
void* lazySMP(void* arg) {
  worker_info_t* worker = (worker_info_t*)arg;
  entry_point(worker->args, worker->ret);
  return NULL;
}

// Makes call to entry_point -> make call to searchRoot -> searchRoot in
// search.c
void UciBeginSearch(position_t* p, int depth, double tme) {

  // Setup for the barrier
  pthread_mutex_lock(&entry_mutex);

  // entry_point_args args;
  // args.depth = depth;
  // args.p = p;
  // args.tme = tme;
  // node_count_serial = 0;

  // entry_point_ret ret_lookup;

  // If non-NULL, means that lookup table was used to determine best move
  // ret.lookup_best_move = NULL;

  //  - -- - - -- - - LAZY SMP- -- - - -- - - -- - - -- -

  // Create worker_infos_t for each thread
  move_t subpvs[NUM_THREADS][MAX_PLY_IN_SEARCH];
  entry_point_args eargs[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    worker_info_t* cur_worker = &(worker_infos[i]);
    // memcpy(cur_worker->p, p, sizeof(position_t));

    entry_point_args* args = &eargs[i];
    args->depth = depth;  // TODO: perturb
    args->p = p;          // each need own?
    args->tme = tme;
    args->subpv = subpvs[i];
    node_count_serial = 0;
    cur_worker->args = args;
    cur_worker->args->top_score = 0;

    // entry_point_ret ret;
    // ret.lookup_best_move = NULL;
    cur_worker->ret = &((entry_point_ret){.lookup_best_move = NULL});
  }

  // printf("collecting\n");

  // spawn the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    if (pthread_create(&threads[i], NULL, lazySMP, &(worker_infos[i])) != 0) {
      perror("Failed to create thread");
      exit(1);
    }
  }
  // printf("got THREADS\n");

  // entry_point(&args, &ret);

  // wait for other threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // printf("joined threads\n");

  // Merge step:  TODO: UPDATE
  score_t global_best_score = INT16_MIN;
  for (int i = 0; i < NUM_THREADS; i++) {
    // printf("good for thread %d\n", i);
    worker_info_t* worker = &(worker_infos[i]);

    // see if we found best move from lookup table
    if (NULL != worker->ret->lookup_best_move) {
      fprintf(OUT, "bestmove %s\n", worker->ret->lookup_best_move);
      return;
    }

    // otherwise: update global best_score
    if (worker_infos[i].args->top_score >= global_best_score) {
      // printf("b\n");
      bestMoveSoFar = worker_infos[i].args->subpv[0];
      global_best_score = worker_infos[i].args->top_score;
    }
    // printf("c\n");
  }

  // printf("made it out\n");
  //  - -- - - -- - - - -- - - -- - - -- - - -- -

  // Check if `entry_point` found a best move using the lookup table
  // if (ret_lookup.lookup_best_move) {
  //   fprintf(OUT, "bestmove %s\n", ret_lookup.lookup_best_move);
  // } else {
  // print bestMovesoFar
  char bms[MAX_CHARS_IN_MOVE];
  move_to_str(bestMoveSoFar, bms, MAX_CHARS_IN_MOVE);
  snprintf(theMove, MAX_CHARS_IN_MOVE, "%s", bms);
  fprintf(OUT, "bestmove %s\n", bms);
  // }

  return;
}

// -----------------------------------------------------------------------------
// argparse help
// -----------------------------------------------------------------------------

// print help messages in uci
void help() {
  fprintf(OUT, "info eval      - Evaluate current position.\n");
  fprintf(OUT, "info display   - Display current board state.\n");
  fprintf(OUT, "info generate  - Generate all possible moves.\n");
  fprintf(OUT,
          "info status    - Display game status as of last move. Possible "
          "values are:\n");
  fprintf(
      OUT,
      "info               mate - white wins, mate - black wins, draw, ok\n");
  fprintf(
      OUT,
      "info go        - Search from current state. Possible arguments are:\n");
  fprintf(OUT,
          "info               depth <depth>:     search until depth <depth>\n");
  fprintf(OUT,
          "info "
          "              time <time_limit>: search assume you have <time>"
          " amount of time\n");
  fprintf(OUT, "info                                  for the whole game.\n");
  fprintf(OUT,
          "info "
          "              inc <time_inc>:    set the Fischer time increment"
          " for the search\n");
  fprintf(
      OUT,
      "info             Both time arguments are specified in milliseconds.\n");
  fprintf(OUT, "info             Sample usage: \n");
  fprintf(OUT, "info                 go depth 4: search until depth 4\n");
  fprintf(OUT, "info help      - Display help (this info).\n");
  fprintf(OUT,
          "info "
          "isready   - Ask if the UCI engine is ready, if so it echoes"
          " \"readyok\".\n");
  fprintf(OUT,
          "info "
          "            This is mainly used to synchronize the engine with the"
          " GUI.\n");
  fprintf(OUT, "info move      - Make a move for current player.\n");
  fprintf(OUT,
          "info undomove  - undo a move previously done by 'move.'"
          "No effect if there are no moves to undo\n");
  fprintf(OUT, "info             Sample usage: \n");
  fprintf(OUT, "info                 move j0j1: move a piece from j0 to j1\n");
  fprintf(OUT,
          "info "
          "perft     - Output the number of possible moves up to a given"
          " depth.\n");
  fprintf(OUT, "info             Used to verify move the generator.\n");
  fprintf(OUT, "info             Sample usage: \n");
  fprintf(OUT,
          "info "
          "                depth 3: generate all possible moves for"
          " depth 1--3\n");
  fprintf(OUT,
          "info "
          "position  - Set up the board using the fenstring given.  Possible"
          " arguments are:\n");
  fprintf(OUT,
          "info "
          "              startpos:     set up the board with default starting"
          " position.\n");
  fprintf(OUT,
          "info "
          "              endgame:      set up the board with endgame"
          " configuration.\n");
  fprintf(OUT,
          "info "
          "              fen <string>: set up the board using the given"
          " fenstring <string>.\n");
  fprintf(OUT,
          "info "
          "                            See doc/engine-interface.txt for more"
          " info \n");
  fprintf(OUT, "info                             on fen notation.\n");
  fprintf(OUT, "info             Sample usage: \n");
  fprintf(OUT,
          "info "
          "                position endgame: set up the board so that only"
          " monarchs remain\n");
  fprintf(OUT, "info quit      - Quit this program\n");
  fprintf(OUT,
          "info "
          "setoption - Set configuration options used in the engine,"
          " the format is: \n");
  fprintf(OUT, "info             setoption name <name> value <val>.\n");
  fprintf(OUT,
          "info "
          "            Use the comment \"uci\" to see possible options and"
          " their current values\n");
  fprintf(OUT, "info             Sample usage: \n");
  fprintf(OUT,
          "info "
          "                setoption name fut_depth value 4: set"
          " fut_depth to 4\n");
  fprintf(OUT, "info uci       - Display UCI version and options\n");
  fprintf(OUT,
          "info validmoves - Display valid moves from a board position "
          "given by input fen\n");
  fprintf(OUT,
          "info vcmoves - Display valid moves from the current "
          "gameplay board position\n");
  fprintf(OUT, "\n");
}

// Get next token in s[] and put into token[]. Strips quotes.
// Side effects modify ps[].
int parse_string_q(char* s, char* token[]) {
  int token_count = 0;
  parse_state_t state = NONWHITESPACE_STARTS;

  while (*s != '\0') {
    switch (state) {
      case NONWHITESPACE_STARTS:
        switch (*s) {
          case ' ':
          case '\t':
          case '\n':
          case '\r':
          case '#':
            *s = '\0';
            break;
          case '"':
            state = QUOTE_ENDS;
            *s = '\0';
            if (*(s + 1) == '\0') {
              fprintf(stderr, "Input parse error: no end of quoted string\n");
              return 0;  // Parse error
            }
            token[token_count++] = s + 1;
            break;
          default:  // nonwhitespace, nonquote
            state = WHITESPACE_ENDS;
            token[token_count++] = s;
        }
        break;

      case WHITESPACE_ENDS:
        switch (*s) {
          case ' ':
          case '\t':
          case '\n':
          case '\r':
          case '#':
            state = NONWHITESPACE_STARTS;
            *s = '\0';
            break;
          case '"':
            fprintf(stderr, "Input parse error: misplaced quote\n");
            return 0;  // Parse error
            break;
          default:  // nonwhitespace, nonquote
            break;
        }
        break;

      case QUOTE_ENDS:
        switch (*s) {
          case ' ':
          case '\t':
          case '\n':
          case '\r':
          case '#':
            break;
          case '"':
            state = NONWHITESPACE_STARTS;
            *s = '\0';
            if (*(s + 1) != '\0' && *(s + 1) != ' ' && *(s + 1) != '\t' &&
                *(s + 1) != '\n' && *(s + 1) != '\r') {
              fprintf(stderr,
                      "Input parse error: quoted string must be followed "
                      "by white space\n");
              fprintf(stderr, "ASCII char: %d\n", (int)*(s + 1));
              return 0;  // Parse error
            }
            break;
          default:  // nonwhitespace, nonquote
            break;
        }
        break;
    }
    s++;
  }
  if (state == QUOTE_ENDS) {
    fprintf(stderr, "Input parse error: no end quote on quoted string\n");
    return 0;  // Parse error
  }

  return token_count;
}

void init_options() {
  for (int j = 0; iopts[j].name[0] != 0; j++) {
    tbassert(iopts[j].min <= iopts[j].dfault, "min: %d, dfault: %d\n",
             iopts[j].min, iopts[j].dfault);
    tbassert(iopts[j].max >= iopts[j].dfault, "max: %d, dfault: %d\n",
             iopts[j].max, iopts[j].dfault);
    *iopts[j].var = iopts[j].dfault;
  }
}

void print_options() {
  for (int j = 0; iopts[j].name[0] != 0; j++) {
    fprintf(OUT, "option name %s type spin value %d default %d min %d max %d\n",
            iopts[j].name, *iopts[j].var, iopts[j].dfault, iopts[j].min,
            iopts[j].max);
  }
  return;
}

void write_laser(position_t* np, char* laser_origin_str, char* laser_str) {
  laser_t laser = get_laser_origin(&np->board, opp_color(color_to_move_of(np)));
  int length = 0;
  square_to_str(laser.sq, laser_origin_str, 5);
  while (!square_eq(laser.sq, INVALID_SQUARE) && !laser.is_hit) {
    laser_str[length++] = laser.beam_dir.is_file_dir
                              ? file_dir_to_char(laser.beam_dir.file_dir, true)
                              : rank_dir_to_char(laser.beam_dir.rank_dir, true);
    step_laser(&np->board, &laser);
  }
  laser_str[length] = 0;
}

// -----------------------------------------------------------------------------
// main - implements the UCI protocol. The command line interface is
// described in doc/engine-interface.txt
// -----------------------------------------------------------------------------
//
// Note: Prefix any printed lines with the token "info" if the line
// is intended for a human operator should be ignored by an automatic
// agent using UCI to communicate with this bot.

int main(int argc, char* argv[]) {
  position_t* gme = (position_t*)malloc(sizeof(position_t) * MAX_PLY_IN_GAME);

  // initialize workers array
  // TODO --> update
  for (int i = 0; i < NUM_THREADS; i++) {
    // printf("trying\n");
    // worker_infos[i] = (worker_info_t) malloc(sizeof(worker_info_t));
    worker_infos[i].args = (entry_point_args*)malloc(sizeof(entry_point_args));
    worker_infos[i].ret = (entry_point_ret*)malloc(sizeof(entry_point_ret));
    worker_infos[i].ret->lookup_best_move = (char*)malloc(4 * sizeof(char));
    // worker_infos[i].args->top_score = INT16_MIN;
  }
  // printf("done\n");

  setbuf(stdout, NULL);
  setbuf(stdin, NULL);

  OUT = stdout;

  if (argc > 1) {
    const char* fname = argv[1];
    IN = fopen(fname, "r");
    if (IN == NULL) {
      fprintf(OUT, "Could not open file: %s\n", fname);
      return -1;
    }
  } else {
    IN = stdin;
  }

  init_options();
  init_zob();

  char** tok =
      (char**)malloc(sizeof(char*) * MAX_CHARS_IN_TOKEN * MAX_PLY_IN_GAME);
  int ix = 0;  // index of which position we are operating on

  // input string - last message from UCI interface
  // big enough to support 4000 moves
  char* istr = (char*)malloc(sizeof(char) * 24000);

  tt_make_hashtable(HASH);             // initial hash table
  fen_to_pos(&gme[ix], STARTPOS_FEN);  // initialize with the starting position

  //  Check to make sure we don't loop infinitely if we don't get input.
  bool saw_input = false;
  double start_time = milliseconds();

  while (true) {
    // fprintf(OUT, "---------------\n");
    int n;

    if (fgets(istr, 20478, IN) != NULL) {
      int token_count = parse_string_q(istr, tok);

      if (token_count == 0) {  // no input
        if (!saw_input && milliseconds() - start_time > 1000 * 5) {
          fprintf(OUT,
                  "info Received no commands after 5 seconds, terminating "
                  "program\n");
          break;
        }
        continue;
      } else {
        saw_input = true;
      }

      if (strcmp(tok[0], "quit") == 0) {
        break;
      }

      if (strcmp(tok[0], "printfen") == 0) {
        char fen[200];
        pos_to_fen(&gme[ix], fen);
        fprintf(OUT, "%s\n", fen);
        continue;
      }

      if (strcmp(tok[0], "validmoves") == 0) {
        if (token_count < 2) {  // no input
          fprintf(OUT, "info Second argument (fen) required.\n");
          continue;
        }
        fprintf(OUT, "start\n");
        position_t p, np;
        int error = fen_to_pos(&p, tok[1]);
        if (error == 0) {
          sortable_move_t lst[MAX_NUM_MOVES];
          int num_moves = generate_all(&p, lst);
          for (int i = 0; i < num_moves; ++i) {
            char mv_str[MAX_CHARS_IN_MOVE];
            move_t mv = get_move(lst[i]);
            move_to_str(mv, mv_str, MAX_CHARS_IN_MOVE);
            char laser_origin_str[5];
            char laser_str[300];
            move_piece(&p, &np, mv);
            char keyframe_fen[200];
            pos_to_fen(&np, keyframe_fen);
            write_laser(&np, laser_origin_str, laser_str);
            position_t next;
            execute_turn(&p, &next, mv, false);
            bool white_wins = player_wins(&next, WHITE);
            bool black_wins = player_wins(&next, BLACK);
            bool draws = is_draw(&next);
            char fen[200];
            pos_to_fen(&next, fen);
            fprintf(OUT, "%s,%s,%s,%s,%s,%s\n", mv_str, laser_origin_str,
                    laser_str, keyframe_fen, fen,
                    (white_wins ? "wwin"
                                : (black_wins ? "bwin"
                                              : (draws ? "draw" : "ongoing"))));
          }
        }
        fprintf(OUT, "end\n");
        continue;
      }

      if (strcmp(tok[0], "fenvalid") == 0) {
        if (token_count < 2) {  // no input
          fprintf(OUT, "info Second argument (fen) required.\n");
          continue;
        }
        position_t p;
        int error = fen_to_pos(&p, tok[1]);
        printf("%s\n", (error == 0) ? "valid" : "invalid");
        continue;
      }

      if (strcmp(tok[0], "position") == 0) {
        n = 0;
        if (token_count < 2) {  // no input
          fprintf(OUT,
                  "info Second argument required.  Use 'help' to see valid "
                  "commands.\n");
          continue;
        }

        if (strcmp(tok[1], "startpos") == 0) {
          ix = 0;
          fen_to_pos(&gme[ix], STARTPOS_FEN);
          n = 2;
        } else if (strcmp(tok[1], "endgame") == 0) {
          ix = 0;
          fen_to_pos(&gme[ix], ENDGAME_FEN);
          n = 2;
        } else if (strcmp(tok[1], "fen") == 0) {
          if (token_count < 3) {  // no input
            fprintf(OUT, "info Third argument (the fen string) required.\n");
            continue;
          }
          ix = 0;
          n = 3;
          char fen_tok[MAX_FEN_CHARS];
          strncpy(fen_tok, tok[2], MAX_FEN_CHARS);
          if (token_count >= 4 &&
              (strncmp(tok[3], "B", 1) == 0 || strncmp(tok[3], "W", 1) == 0)) {
            n++;
            strncat(fen_tok, " ", MAX_FEN_CHARS - strlen(fen_tok) - 1);
            strncat(fen_tok, tok[3], MAX_FEN_CHARS - strlen(fen_tok) - 1);
          }
          fen_to_pos(&gme[ix], fen_tok);
        }

        int save_ix = ix;
        if (token_count > n + 1) {
          for (int j = n + 1; j < token_count; j++) {
            victims_t victims =
                make_from_string(&gme[ix], &gme[ix + 1], tok[j]);
            if (is_ILLEGAL(victims)) {
              fprintf(OUT, "info string Move %s is illegal\n", tok[j]);
              ix = save_ix;
              // breaks multiple loops.
              goto next_command;
            } else {
              ix++;
            }
          }
        }

      next_command:
        continue;
      }

      if (strcmp(tok[0], "move") == 0) {
        victims_t victims = make_from_string(&gme[ix], &gme[ix + 1], tok[1]);
        if (token_count < 2) {  // no input
          fprintf(OUT, "info Second argument (move position) required.\n");
          continue;
        }
        if (is_ILLEGAL(victims)) {
          fprintf(OUT, "info Illegal move %s\n", tok[1]);
          fprintf(OUT,
                  "move victims -1\n");  // DO NOT CHANGE THIS LINE!!! needs to
                                         // be this format for the autotester
        } else {
          ix++;
          display(&gme[ix]);
          fprintf(OUT, "move victims %d\n",
                  victims.count);  // DO NOT CHANGE THIS LINE!!! needs to
                                   // be this format for the autotester
        }
        continue;
      }

      if (strcmp(tok[0], "uci") == 0) {
        // TODO(you): Change the name & version once you start modifying the
        // code!
        fprintf(OUT, "id name %s version %s\n", "Leiserchess", VERSION);
        fprintf(OUT, "id author %s\n",
                "Don Dailey, Charles E. Leiserson, and the staff of MIT 6.106");
        print_options();
        printf("uciok\n");
        continue;
      }

      if (strcmp(tok[0], "status") == 0) {
        if (player_wins(&gme[ix], BLACK))
          fprintf(OUT, "status mate - black wins\n");
        else if (player_wins(&gme[ix], WHITE))
          fprintf(OUT, "status mate - white wins\n");
        else if (is_draw(&gme[ix]))
          fprintf(OUT, "status draw\n");
        else
          fprintf(OUT, "status ok\n");
        continue;
      }

      if (strcmp(tok[0], "isready") == 0) {
        fprintf(OUT, "readyok\n");
        continue;
      }

      if (strcmp(tok[0], "setoption") == 0) {
        int sostate = 0;
        char name[MAX_CHARS_IN_TOKEN];
        char value[MAX_CHARS_IN_TOKEN];

        strncpy(name, "", MAX_CHARS_IN_TOKEN);
        strncpy(value, "", MAX_CHARS_IN_TOKEN);

        for (int i = 1; i < token_count; i++) {
          if (strcmp(tok[i], "name") == 0) {
            sostate = 1;
            continue;
          }
          if (strcmp(tok[i], "value") == 0) {
            sostate = 2;
            continue;
          }
          if (sostate == 1) {
            // we subtract 1 from the length to account for the
            // additional terminating '\0' that strncat appends
            strncat(name, " ", MAX_CHARS_IN_TOKEN - strlen(name) - 1);
            strncat(name, tok[i], MAX_CHARS_IN_TOKEN - strlen(name) - 1);
            continue;
          }

          if (sostate == 2) {
            strncat(value, " ", MAX_CHARS_IN_TOKEN - strlen(value) - 1);
            strncat(value, tok[i], MAX_CHARS_IN_TOKEN - strlen(value) - 1);
            if (i + 1 < token_count) {
              strncat(value, " ", MAX_CHARS_IN_TOKEN - strlen(value) - 1);
              strncat(value, tok[i + 1],
                      MAX_CHARS_IN_TOKEN - strlen(value) - 1);
              i++;
            }
            continue;
          }
        }

        lower_case(name);
        lower_case(value);

        // see if option is in the configurable integer parameters
        {
          bool recognized = false;
          for (int j = 0; iopts[j].name[0] != 0; j++) {
            char loc[MAX_CHARS_IN_TOKEN];

            snprintf(loc, MAX_CHARS_IN_TOKEN, "%s", iopts[j].name);
            lower_case(loc);
            if (strcmp(name + 1, loc) == 0) {
              recognized = true;
              int v = strtol(value + 1, (char**)NULL, 10);
              if (v < iopts[j].min) {
                v = iopts[j].min;
              }
              if (v > iopts[j].max) {
                v = iopts[j].max;
              }
              fprintf(OUT, "info setting %s to %d\n", iopts[j].name, v);
              *(iopts[j].var) = v;

              if (strcmp(name + 1, "hash") == 0) {
                tt_resize_hashtable(HASH);
                fprintf(OUT,
                        "info string Hash table set to %d records of "
                        "%zu bytes each\n",
                        tt_get_num_of_records(), tt_get_bytes_per_record());
                fprintf(OUT, "info string Total hash table size: %zu bytes\n",
                        tt_get_num_of_records() * tt_get_bytes_per_record());
              }
              if (strcmp(name + 1, "reset_rng") == 0) {
                fprintf(OUT, "info string reset the rng\n");
                // if setting the random seed we need to reinit the zob
                init_zob();
              }
              break;
            }
          }
          if (!recognized) {
            fprintf(OUT, "info string %s not recognized\n", name + 1);
          }
          continue;
        }
      }

      if (strcmp(tok[0], "help") == 0) {
        help();
        continue;
      }

      if (strcmp(tok[0], "display") == 0) {
        display(&gme[ix]);
        continue;
      }

      if (strcmp(tok[0], "generate") == 0) {
        sortable_move_t lst[MAX_NUM_MOVES];
        int num_moves = generate_all(&gme[ix], lst);
        for (int i = 0; i < num_moves; ++i) {
          if (i == 0) {
            fprintf(OUT, "info ");
          }
          char buf[MAX_CHARS_IN_MOVE];
          move_to_str(get_move(lst[i]), buf, MAX_CHARS_IN_MOVE);
          fprintf(OUT, "%s ", buf);
        }
        fprintf(OUT, "\n");
        continue;
      }

      if (strcmp(tok[0], "eval") == 0) {
        if (token_count == 1) {  // evaluate current position
          score_t score = eval(&gme[ix], true);
          fprintf(OUT, "info score cp %d\n", score);
        } else {  // get and evaluate move
          victims_t victims = make_from_string(&gme[ix], &gme[ix + 1], tok[1]);
          if (is_ILLEGAL(victims)) {
            fprintf(OUT, "info Illegal move\n");
          } else {
            // evaluated from opponent's pov
            score_t score = -eval(&gme[ix + 1], true);
            fprintf(OUT, "info score cp %d\n", score);
          }
        }
        continue;
      }

      if (strcmp(tok[0], "go") == 0) {
        double tme = 0.0;
        double inc = 0.0;
        int depth = INF_DEPTH;
        double goal = INF_TIME;

        // process various tokens here
        for (int n = 1; n < token_count; n++) {
          if (strcmp(tok[n], "depth") == 0) {
            n++;
            depth = strtol(tok[n], (char**)NULL, 10);
            continue;
          }
          if (strcmp(tok[n], "time") == 0) {
            n++;
            tme = strtod(tok[n], (char**)NULL);
            continue;
          }
          if (strcmp(tok[n], "inc") == 0) {
            n++;
            inc = strtod(tok[n], (char**)NULL);
            continue;
          }
        }

        if (depth < INF_DEPTH) {
          UciBeginSearch(&gme[ix], depth, INF_TIME);
        } else {
          goal = tme * 0.02;   // use about 1/50 of main time
          goal += inc * 0.80;  // use most of increment
          // sanity check,  make sure that we don't run ourselves too low
          if (goal > tme / 10.0) {
            goal = tme / 10.0;
          }
          UciBeginSearch(&gme[ix], INF_DEPTH, goal);
        }
        continue;
      }

      if (strcmp(tok[0], "perft") == 0) {  // Sanity check for move generator
                                           // 0 1
                                           // 1 66
                                           // 2 4226
                                           // 3 267674
                                           // 4 17024694
                                           // 5 1071907988
        int depth = 5;
        if (token_count >= 2) {  // Takes a depth argument to test deeper
          depth = strtol(tok[1], (char**)NULL, 10);
        }
        do_perft(&gme[ix], depth);
        continue;
      }
      if (strcmp(tok[0], "depth3") == 0) {
        int count = 0;
        fprintf(OUT, "Depth 3 Moves:\n");

        sortable_move_t lst[MAX_NUM_MOVES];
        int num_moves = generate_all(gme, lst);
        position_t np1, np2;

        for (int i = 0; i < num_moves; i++) {
          move_t mv1 = get_move(lst[i]);
          execute_turn(gme, &np1, mv1, false);

          sortable_move_t lst2[MAX_NUM_MOVES];
          int num_moves2 = generate_all(&np1, lst2);

          for (int j = 0; j < num_moves2; j++) {
            move_t mv2 = get_move(lst2[j]);
            execute_turn(&np1, &np2, mv2, false);

            sortable_move_t lst3[MAX_NUM_MOVES];
            int num_moves3 = generate_all(&np2, lst3);

            for (int k = 0; k < num_moves3; k++) {
              move_t mv3 = get_move(lst3[k]);

              char move_str[MAX_CHARS_IN_MOVE];
              move_to_str(mv3, move_str, MAX_CHARS_IN_MOVE);

              // Debug output to verify each move
              fprintf(OUT, "%s, ", move_str);

              count++;
            }
          }
        }

        fprintf(OUT, "Total moves at depth 3: %d\n", count);
      }

      //     // UCI ADDITIONS
      //     if (strcmp(tok[0], "movehistory") == 0) {
      //       move_t mv;
      //       char buf[MAX_CHARS_IN_MOVE];

      //       fprintf(OUT, "[");

      //       // print move by move
      //       for (int j = 1; j <= ix; j++) {
      //         mv = gme[j].last_move;
      //         move_to_str(mv, buf, sizeof(mv));
      //         fprintf(OUT, "%s, ", buf);
      //       }
      //       fprintf(OUT, "]");
      //       continue;
      //     }

      //     // undo a move previously execute by "move"
      //     if (strcmp(tok[0], "undomove") == 0) {
      //       if (ix > 0) {
      //         ix--; // this gme ix will just be written over with next move
      //         fprintf(OUT, "**undomove succesful**\n");
      //       } else {
      //         fprintf(OUT, "**No moves to undo**\n");
      //       }
      //       display(&gme[ix]);
      //       continue;
      //     }

      //     // displays valid moves based on the current
      //     // board position
      //     if (strcmp(tok[0], "vcmoves") == 0) {
      //       fprintf(OUT, "start\n");
      //       position_t p = gme[ix];
      //       position_t np;
      //       sortable_move_t lst[MAX_NUM_MOVES];
      //       int num_moves = generate_all(&p, lst);

      //       // iterate over all possible moves
      //       for (int i = 0; i < num_moves; ++i) {
      //         char mv_str[MAX_CHARS_IN_MOVE];
      //         move_t mv = get_move(lst[i]);
      //         move_to_str(mv, mv_str, MAX_CHARS_IN_MOVE);
      //         char laser_origin_str[5];
      //         char laser_str[300];
      //         move_piece(&p, &np, mv);
      //         char keyframe_fen[200];
      //         pos_to_fen(&np, keyframe_fen);
      //         write_laser(&np, laser_origin_str, laser_str);
      //         position_t next;
      //         execute_turn(&p, &next, mv, false);
      //         bool white_wins = player_wins(&next, WHITE);
      //         bool black_wins = player_wins(&next, BLACK);
      //         bool draws = is_draw(&next);
      //         char fen[200];
      //         pos_to_fen(&next, fen);
      //         fprintf(OUT, "%s: %s,%s,%s,%s,%s\n", mv_str, laser_origin_str,
      //                 laser_str, keyframe_fen, fen,
      //                 (white_wins ? "wwin"
      //                             : (black_wins ? "bwin"
      //                                           : (draws ? "draw" :
      //                                           "ongoing"))));
      //         }
      //         fprintf(OUT, "end\n");
      //         continue;
      //       }

      fprintf(OUT,
              "info Illegal command.  Use 'help' to see possible options.\n");
      continue;
    }
  }

  tt_free_hashtable();
  return 0;
}