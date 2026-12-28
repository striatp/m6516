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
    FORBIDDEN_MEMORY_WRITE
} error_code_t;

typedef struct MemoryController
{
    memory_t *mem_array;
    mmio_region_t *regions;
    word_t regions_count;
    eeprom_t *eeprom;
} memory_controller_t;

typedef struct CPU
{
    word_t V[16];

    word_t PC; // must point to booting address in ROM at init time
    word_t SP;
    error_code_t error; // each iteration it checks for error

    memory_controller_t *memc;
} cpu_t;

#endif // HARDWARE_PROCESSOR_CPU_H
