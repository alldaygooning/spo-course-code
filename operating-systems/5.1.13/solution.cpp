#include <cstdint>
#include <fstream>
#include <stdexcept>

#define ELF_NIDENT 16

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

std::uintptr_t entry_point(const char *name) {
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

    return static_cast<std::uintptr_t>(header.e_entry);
}
