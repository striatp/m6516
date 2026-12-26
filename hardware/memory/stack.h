#ifndef HARDWARE_MEMORY_STACK_H
#define HARDWARE_MEMORY_STACK_H

#include "common/types.h"
#include "hardware/processor/cpu.h"

void stack_push_b(cpu_t *cpu, byte_t data);
void stack_push_w(cpu_t *cpu, word_t data);

byte_t stack_pop_b(cpu_t *cpu);
word_t stack_pop_w(cpu_t *cpu);

#endif // HARDWARE_MEMORY_STACK_H
