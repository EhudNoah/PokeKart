CC = gcc
CFLAGS = -Wall -Wextra -Iincludes
LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

SOURCES = config.c interface.c pokemon.c combat.c joueur.c partie.c

.PHONY: all test run run-test clean

all : builds
	$(CC) $(CFLAGS) main.c $(SOURCES) -o builds/main.exe $(LDLIBS)


test: builds
	$(CC) $(CFLAGS) tests/test.c $(SOURCES) -o builds/test.exe $(LDLIBS)


run: all
	./builds/main.exe

run-test: test
	./builds/test.exe
	
builds: 
	mkdir builds

clean:
	cmd /C "if exist builds\main.exe del builds\main.exe"
	cmd /C "if exist builds\test.exe del builds\test.exe"