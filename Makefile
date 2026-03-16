CC = gcc
CFLAGS = -Wall
SRC = main.c comments.c inclusion.c macro.c
OUT = my_preprocessor

.PHONY: all clean

all:
	$(CC) $(CFLAGS) -o $(OUT) $(SRC)

clean:
	rm -f $(OUT) *.i

