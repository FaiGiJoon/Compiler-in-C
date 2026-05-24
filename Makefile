CC = gcc
CFLAGS = -Wall -g

tiny: main.o lexer.o parser.o codegen.o
	$(CC) $(CFLAGS) -o tiny main.o lexer.o parser.o codegen.o

main.o: main.c tiny.h
	$(CC) $(CFLAGS) -c main.c

lexer.o: lexer.c tiny.h
	$(CC) $(CFLAGS) -c lexer.c

parser.o: parser.c tiny.h
	$(CC) $(CFLAGS) -c parser.c

codegen.o: codegen.c tiny.h
	$(CC) $(CFLAGS) -c codegen.c

clean:
	rm -f tiny *.o
