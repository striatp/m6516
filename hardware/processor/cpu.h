#ifndef HARDWARE_PROCESSOR_CPU_H
#define HARDWARE_PROCESSOR_CPU_H

#include "common/types.h"
#include "hardware/memory/eeprom.h"
#include "hardware/memory/mmio.h"

typedef struct Memory memory_t;

typedef enum ErrorCode
{
    OK,
    STACK_OVERFLOW_NEGATIVE,
    STACK_OVERFLOW_POSITIVE,
    FORBIDDEN_MEMORY_WRITE,
    UNKNOWN_INSTRUCTION,
    REGISTER_OVERFLOW
} error_code_t;

typedef struct MemoryController
{
    memory_t *mem_array;
    mmio_region_t *regions;
    word_t regions_count;
    eeprom_t *eeprom;
} memory_controller_t;

#define FLAG_CF_MASK (1u << 0)
#define FLAG_PF_MASK (1u << 1)
#define FLAG_OF_MASK (1u << 2)
#define FLAG_AF_MASK (1u << 3)
#define FLAG_ZF_MASK (1u << 4)
#define FLAG_SF_MASK (1u << 5)

typedef struct CPU
{
    word_t V[16];
    byte_t flags;

    word_t PC; // must point to booting address in ROM at init time
    word_t SP;
    error_code_t error; // each iteration it checks for error

    memory_controller_t *memc;
} cpu_t;

typedef struct InstructionData
{
    byte_t prefix;
    byte_t flags;

    byte_t opcode;

    byte_t next_byte1;
    byte_t next_byte2;
    byte_t next_byte3;

    word_t next_word1;
    word_t next_word2;
    word_t next_word3;

    uint8_t op1_reg;
    uint8_t op2_reg;
    uint8_t op3_reg;
} instruction_data_t;

instruction_data_t *get_instruction_data(cpu_t *cpu);

void execute(cpu_t *cpu);

#endif // HARDWARE_PROCESSOR_CPU_H
