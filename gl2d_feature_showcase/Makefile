.PHONY: clean

game: main.c gl2d.c
	gcc main.c gl2d.c -o game -lglfw -lXrandr -lX11 -lGL -lGLU -lm -Wall

clean:
	rm game
