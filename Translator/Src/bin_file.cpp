#include <elf.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void CreateELF(const char* filename, unsigned char* code, size_t code_size, unsigned char* data, size_t data_size) {

    Elf64_Ehdr ehdr = {
        .e_ident = {ELFMAG0, ELFMAG1, ELFMAG2, ELFMAG3, ELFCLASS64, ELFDATA2LSB, EV_CURRENT},
        .e_type = ET_EXEC,
        .e_machine = EM_X86_64,
        .e_version = EV_CURRENT,
        .e_entry = 0x401000,  // Точка входа = адрес загрузки кода
        .e_phoff = sizeof(Elf64_Ehdr),
        .e_shoff = 0,
        .e_flags = 0,
        .e_ehsize = sizeof(Elf64_Ehdr),
        .e_phentsize = sizeof(Elf64_Phdr),
        .e_phnum = (unsigned short)((data != NULL)? 2: 1),
        .e_shentsize = 0,
        .e_shnum = 0,
        .e_shstrndx = 0
    };

    FILE* fd = fopen(filename, "wb");
    fwrite(&ehdr, 1, sizeof(ehdr), fd);

    Elf64_Phdr phdr = {
        .p_type = PT_LOAD,
        .p_flags = PF_R | PF_X,
        .p_offset = 0x1000,    // Код начинается с 0x1000 в файле
        .p_vaddr = 0x401000,   // И загружается по 0x401000 в память
        .p_paddr = 0x401000,
        .p_filesz = code_size,
        .p_memsz = code_size,
        .p_align = 0x1000
    };
    
    fwrite(&phdr, 1, sizeof(phdr), fd);

    if(data != NULL) {
        
        unsigned long long data_offset = (((0x1000 + code_size - 1) >> 12) + 1) << 12;

        phdr = {
            .p_type = PT_LOAD,
            .p_flags = PF_R | PF_W,
            .p_offset = data_offset,
            .p_vaddr = 0x400000 + data_offset,
            .p_paddr = 0x400000 + data_offset,
            .p_filesz = data_size,
            .p_memsz = data_size,
            .p_align = 0x1000
        };
        
        fwrite(&phdr, 1, sizeof(phdr), fd);
    }
    
    size_t headers_size = sizeof(ehdr) + sizeof(phdr) * ((data != NULL)? 2: 1);
    size_t aligment_size = 0x1000 - headers_size;
    char zeros_code[aligment_size];
    memset(zeros_code, 0, aligment_size);
    fwrite(zeros_code, 1, aligment_size, fd);
    
    fwrite(code, 1, code_size, fd);

    if(data != NULL) {
        aligment_size = (0x1000 - (code_size % 0x1000)) % 0x1000; 
        char zeros_data[aligment_size];
        memset(zeros_data, 0, aligment_size);
        fwrite(&zeros_data, 1, aligment_size, fd);
        
        fwrite(data, 1, data_size, fd);
    }

    fclose(fd);

    char buf[64];
    sprintf(buf, "chmod 755 %s", filename);
    system(buf);
}

