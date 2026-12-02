CXX = g++
CXXFLAGS = -std=c++14 -Wall

all: ReplacementAssignment

ReplacementAssignment: main.cpp ReplacementMethods.h
	$(CXX) $(CXXFLAGS) -o ReplacementAssignment main.cpp

short-loop: short-loop.asm
	nasm -f elf64 short-loop.asm -o short-loop.o
	ld short-loop.o -o short-loop

clean:
	rm -f ReplacementAssignment short-loop short-loop.o