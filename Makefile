.PHONY: all clean
all: lab_app

clean: 
	rm -rf lab_app *.o
main.o: main.c
		gcc -c -o main.o main.c
Deck.o: Deck.c
		gcc -c -o Deck.o Deck.c
Input.o: Input.c
		gcc -c -o Input.o Input.c
Sort.o: Sort.c
		gcc -c -o Sort.o Sort.c
File.o: File.c
		gcc -c -o File.o File.c
lab_app: main.o Deck.o Sort.o Input.o File.o
	 	gcc -o lab_app main.o Deck.o Sort.o Input.o File.o