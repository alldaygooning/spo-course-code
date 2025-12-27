#include <cstdint>
#include <cstddef>
#include <fstream>
#include <stdexcept>

#define ELF_NIDENT 16
#define PT_LOAD 1

struct elf_hdr {
    std::uint8_t e_ident[ELF_NIDENT];
    std::uint16_t e_type;
    std::uint16_t e_machine;
    std::uint32_t e_version;
    std::uint64_t e_entry;
    std::uint64_t e_phoff;
    std::uint64_t e_shoff;
    std::uint32_t e_flags;
    std::uint16_t e_ehsize;
    std::uint16_t e_phentsize;
    std::uint16_t e_phnum;
    std::uint16_t e_shentsize;
    std::uint16_t e_shnum;
    std::uint16_t e_shstrndx;
} __attribute__((packed));

struct elf_phdr {
    std::uint32_t p_type;
    std::uint32_t p_flags;
    std::uint64_t p_offset;
    std::uint64_t p_vaddr;
    std::uint64_t p_paddr;
    std::uint64_t p_filesz;
    std::uint64_t p_memsz;
    std::uint64_t p_align;
} __attribute__((packed));

std::size_t space(const char *name) {
    std::ifstream file(name, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file");
    }

    elf_hdr header;
    file.read(reinterpret_cast<char*>(&header), sizeof(header));

    if (!file || header.e_ident[0] != 0x7F ||
                 header.e_ident[1] != 'E' ||
                 header.e_ident[2] != 'L' ||
                 header.e_ident[3] != 'F') {
        throw std::runtime_error("Not a valid ELF file");
    }

    file.seekg(header.e_phoff);
    std::size_t total_space = 0;

    for (std::uint16_t i = 0; i < header.e_phnum; ++i) {
        elf_phdr phdr;
        file.read(reinterpret_cast<char*>(&phdr), sizeof(phdr));

        if (!file) {
            throw std::runtime_error("Failed to read program header");
        }

        if (phdr.p_type == PT_LOAD) {
            total_space += phdr.p_memsz;
        }
    }

    return total_space;
}
