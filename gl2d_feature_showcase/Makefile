CC      := gcc
AR      := ar
CFLAGS  := -O2 -Wall -Wextra -I. -DGLFW_STATIC
LDFLAGS := -static -L.
LIBS    := -lgl2d -lglfw -lopengl32 -lglu32 -lgdi32 -lwinmm -lm

.PHONY: all clean

all: game.exe

libgl2d.a: gl2d.o
	$(AR) rcs $@ $^

gl2d.o: gl2d.c gl2d.h glfw.h
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c gl2d.h glfw.h
	$(CC) $(CFLAGS) -c $< -o $@

game.exe: main.o libgl2d.a
	$(CC) $(LDFLAGS) $^ $(LIBS) -mwindows -o $@

clean:
	rm -f main.o gl2d.o libgl2d.a game.exe
