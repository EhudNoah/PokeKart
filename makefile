CC = gcc
CFLAGS = -Wall -Wextra -Iincludes
LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

SOURCES = config.c interface.c pokemon.c

.PHONY: test

test:
	$(CC) $(CFLAGS) tests/test.c $(SOURCES) -o builds/test.exe $(LDLIBS)