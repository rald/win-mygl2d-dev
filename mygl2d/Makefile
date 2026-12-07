.PHONY: clean

game: main.c gl2d.c
	gcc main.c gl2d.c -o game -I. -L. -lgl2d -lglfw -lopengl32 -lglu32 -lm -Wall

clean:
	rm game
