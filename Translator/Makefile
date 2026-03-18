CC = g++
NAME = translator
CFLAGS = -I ./Include
HEADERS = $(wildcard Include/*.h)
SOURCES = $(wildcard Src/*.cpp)
SRC = $(patsubst %.cpp, build/%.o, $(notdir $(SOURCES)))

all: createDir $(NAME)

$(NAME): $(SRC)
	$(CC) $(SRC) -o $@.x

createDir:
	mkdir -p build

build/%.o: Src/$(notdir %.cpp)
	$(CC) $(CFLAGS) -c $< -o $@

# .PHONY : clear
clear:
	rm -r build
	rm $(NAME)

asm: test.asm
	nasm -f elf64 test.asm 
	ld test.o -o test

disassembly: test
	objdump -D test