#ifndef HARDWARE_MEMORY_MEMORY_H
#define HARDWARE_MEMORY_MEMORY_H

#include "common/types.h"
#include "hardware/memory/eeprom.h"
#include "hardware/memory/mmio.h"

#define MEMORY_SIZE (1u << 16)

#define MEM_STACK_B 0x0000 // '_B' for 'begin'
#define MEM_STACK_E 0x0FFF // '_E' for 'end'
#define MEM_ROM_B 0x1000
#define MEM_ROM_E 0x17FF
#define MEM_RAM_B 0x1800
#define MEM_RAM_E 0xF7FF
#define MEM_MMIO_B 0xF800
#define MEM_MMIO_E 0xFFFF

#define MEM_B 0x0000
#define MEM_E 0xFFFF

typedef struct Memory
{
    byte_t bytes[MEMORY_SIZE];
} memory_t;

typedef struct MemoryController
{
    memory_t *mem_array;
    mmio_region_t *regions;
    word_t regions_count;
    eeprom_t *eeprom;
} memory_controller_t;

void mem_write_br(memory_controller_t *memc, word_t addr, byte_t data);
void mem_write_wr(memory_controller_t *memc, word_t addr, word_t data);

byte_t mem_read_b(const memory_controller_t *memc, word_t addr);
word_t mem_read_w(const memory_controller_t *memc, word_t addr);

void mem_write_b(memory_controller_t *memc, word_t addr, byte_t data);
void mem_write_w(memory_controller_t *memc, word_t addr, word_t data);

uint8_t load_rom(const memory_controller_t *memc, const char *path);
void mem_reset(memory_controller_t *memc);

#endif // HARDWARE_MEMORY_MEMORY_H
