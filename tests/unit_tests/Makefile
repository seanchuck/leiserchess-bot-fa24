CC := clang-6106

# You may not have the clang-6106 compiler i.e. 
# if you are running running on a platform other than Athena VDI.
#
# clang version 16 works here:
# - To run on Apple ARM CPUs, install Rosetta
# - To use cilk constructs, download the OpenCilk Clang at opencilk.org
# CC := clang

TARGET := test

SRC := test_board.c ../../player/util.c ../../player/tt.c ../../player/fen.c ../../player/move_gen.c ../../player/search.c ../../player/eval.c ../../player/end_game.c ../../player/board.c ../../player/coords.c ../../player/zob.c
OBJ := $(SRC:.c=.o)
DEP := $(OBJ:%.o=%.d)
DEBUG := 1
VERBOSE := 0

COMMONFLAGS := -Wall -Werror -Wextra
CFLAGS := $(COMMONFLAGS) -std=gnu99 -g -march=native
LDFLAGS := $(COMMONFLAGS) -fuse-ld=lld -static -pthread -lm -ldl

ifeq ($(DEBUG),1)
	CFLAGS += -O0 -DDEBUG
else
	CFLAGS += -O3 -DNDEBUG
endif

ifeq ($(VERBOSE),1)
	CFLAGS += -DDEBUG_VERBOSE=1
endif

# Link the leiserchess binary
$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

%.o: %.c Makefile
	$(CC) $(CFLAGS) -MMD -c $< -o $@

-include $(DEP)

.PHONY: default format clean print_local_warning
clean:
	rm -f *.o *.d* *~ $(TARGET)

format:
	clang-format -i --style=file *.c *.h
