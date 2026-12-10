CC = g++
CFLAGS = -Wall -Wextra -std=c++11 -g


TARGET = P4

SRCS = main.cpp scanner.cpp testScanner.cpp parser.cpp testTree.cpp semantics.cpp codeGeneration.cpp
OBJS = main.o scanner.o testScanner.o parser.o testTree.o semantics.o codeGeneration.o

all: $(TARGET)
	
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
