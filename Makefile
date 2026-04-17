all: sudoku

sudoku: main.o sudoku.o
	gcc -o sudoku main.o sudoku.o -lSDL2 -lSDL2_ttf

main.o: src/main.c src/sudoku/sudoku.h
	gcc -c src/main.c -o main.o

sudoku.o: src/sudoku/sudoku.c src/sudoku/sudoku.h
	gcc -c src/sudoku/sudoku.c -o sudoku.o

clean:
	rm -rf *.o sudoku *~