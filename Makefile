CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = lab_app
OBJS = main.o Deck.o Sort.o Input.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c Deck.h Sort.h Input.h
	$(CC) $(CFLAGS) -c main.c

Deck.o: Deck.c Deck.h
	$(CC) $(CFLAGS) -c Deck.c

Sort.o: Sort.c Sort.h Deck.h
	$(CC) $(CFLAGS) -c Sort.c

Input.o: Input.c Input.h Deck.h
	$(CC) $(CFLAGS) -c Input.c

clean:
	rm -f $(OBJS) $(TARGET)
