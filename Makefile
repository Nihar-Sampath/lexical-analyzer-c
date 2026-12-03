CC=gcc
TARGET=lexical_analyzer
OBJS=main.o my_lexical_analyzer.o

$(TARGET):$(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c my_lexical_analyzer.h
	$(CC) -c main.c

my_lexical_analyzer.o: my_lexical_analyzer.c my_lexical_analyzer.h
	$(CC) -c my_lexical_analyzer.c

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: clean