CC = gcc
CFLAGS = -Wall -Wextra -g

mypreprocessor: main.o comment.o macros.o files.o process_file.o
	$(CC) $(CFLAGS) main.o comment.o macros.o files.o process_file.o -o mypreprocessor

main.o: main.c preprocessor.h
	$(CC) $(CFLAGS) -c main.c

comment.o: comment.c preprocessor.h
	$(CC) $(CFLAGS) -c comment.c

macros.o: macros.c preprocessor.h
	$(CC) $(CFLAGS) -c macros.c

files.o: files.c preprocessor.h
	$(CC) $(CFLAGS) -c files.c

process_file.o: process_file.c preprocessor.h
	$(CC) $(CFLAGS) -c process_file.c

clean:
	rm -f *.o mypreprocessor
