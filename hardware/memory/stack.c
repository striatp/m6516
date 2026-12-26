#include "hardware/memory/stack.h"
#include "common/types.h"
#include "hardware/memory/memory.h"
#include "hardware/processor/cpu.h"

void stack_push_b(cpu_t *cpu, byte_t data)
{
    if (cpu->SP == MEM_STACK_B)
    {
        cpu->exec_error = STACK_OVERFLOW_NEGATIVE;
        return;
    }

    cpu->memc->mem_array->bytes[--cpu->SP] = data;
}

void stack_push_w(cpu_t *cpu, word_t data)
{
    if (cpu->SP == MEM_STACK_B)
    {
        cpu->exec_error = STACK_OVERFLOW_NEGATIVE;
        return;
    }

    byte_t upper_b = (byte_t)(data >> 8);
    byte_t lower_b = (byte_t)(data & 0x0F);

    stack_push_b(cpu, upper_b);
    stack_push_b(cpu, lower_b);
}

byte_t stack_pop_b(cpu_t *cpu)
{
    if (cpu->SP == MEM_STACK_E + 1)
    {
        cpu->exec_error = STACK_OVERFLOW_POSITIVE;
        return 0x00;
    }

    return cpu->memc->mem_array->bytes[cpu->SP++];
}

word_t stack_pop_w(cpu_t *cpu)
{
    if (cpu->SP == MEM_STACK_E + 1)
    {
        cpu->exec_error = STACK_OVERFLOW_POSITIVE;
        return 0x00;
    }

    byte_t upper_b = stack_pop_b(cpu);
    byte_t lower_b = stack_pop_b(cpu);

    return (word_t)((upper_b << 8) | lower_b);
}
