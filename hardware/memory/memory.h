#ifndef HARDWARE_MEMORY_MEMORY_H
#define HARDWARE_MEMORY_MEMORY_H

#include "common/types.h"
#include "hardware/processor/cpu.h"

typedef struct CPU cpu_t;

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

void mem_write_br(cpu_t *cpu, word_t addr, byte_t data);
void mem_write_wr(cpu_t *cpu, word_t addr, word_t data);

byte_t mem_read_b(const cpu_t *cpu, word_t addr);
word_t mem_read_w(const cpu_t *cpu, word_t addr);

void mem_write_b(cpu_t *cpu, word_t addr, byte_t data);
void mem_write_w(cpu_t *cpu, word_t addr, word_t data);

void mem_reset(cpu_t *cpu);

#endif // HARDWARE_MEMORY_MEMORY_H
