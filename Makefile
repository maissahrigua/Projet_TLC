CC     = gcc
CFLAGS = -Wall -Wextra -g
TARGET = compiler
SRCS   = main.c lexer.c parser.c tables.c codegen.c

all: $(TARGET)

$(TARGET): $(SRCS) parser.h codegen.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET) test.prog
