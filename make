C=gcc
CFLAGS=-Wall -std=c11
LDFLAGS=-lm -lc
SRC=$(wildcard *.c)
HDR=$(wildcard *.h)
OBJ=$(SRC:.c=.o)
App=Colour_Coded

$(App): $(OBJ) $(HDR)
        $(CC) $(CFLAGS) $(LDFLAGS) -lncurses -ltinfo $^ -o $@

%.o:%.c
        $(CC) $(CFLAGS) -c $^ -o $@

.PHONY: clean

clean:
        rm *.o $(App)
