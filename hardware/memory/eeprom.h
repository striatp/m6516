#ifndef HARDWARE_MEMORY_EEPROM_H
#define HARDWARE_MEMORY_EEPROM_H

#include "common/types.h"

#define ROM_SIZE (1u << 11) // 2048 bytes

typedef struct EEPROM
{
    byte_t bytes[ROM_SIZE];
} eeprom_t;

#endif // HARDWARE_MEMORY_EEPROM_H
