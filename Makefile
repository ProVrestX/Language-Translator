NAME = code
ASFLAGS = -f elf64

# Получаем списки исходников отдельно для C++ и ассемблера
ASM_LIBS_SOURCES = $(wildcard AsmLibs/*.asm)
ASM_SOURCES = $(wildcard Files/*.asm)

# Формируем список объектных файлов
ASM_LIBS_OBJS = $(patsubst %.asm, build/%.o, $(notdir $(ASM_LIBS_SOURCES)))
ASM_OBJS = $(patsubst %.asm, build/%.o, $(notdir $(ASM_SOURCES)))
OBJS = $(ASM_LIBS_OBJS) $(ASM_OBJS)

all: createDir $(NAME)

$(NAME): $(OBJS)
	g++ -no-pie $(OBJS) -o $@.x

# Правило для ассемблерных файлов
build/%.o: Files/%.asm | build
	nasm $(ASFLAGS) $< -o $@

build/%.o: AsmLibs/%.asm | build
	nasm $(ASFLAGS) $< -o $@

createDir:
	@mkdir -p build

clean:
	rm -rf build
	rm code.x
	rm Files/