CC = g++
NAME = compiler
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

.PHONY : clean
clean:
	rm -r build
	rm $(NAME).x