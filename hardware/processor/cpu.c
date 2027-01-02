#include "hardware/processor/cpu.h"
#include "common/types.h"
#include "hardware/memory/memory.h"
#include "hardware/processor/isa.h"
#include <stdio.h>
#include <stdlib.h>

instruction_data_t *get_instruction_data(cpu_t *cpu)
{
    instruction_data_t *data =
        (instruction_data_t *)malloc(sizeof(instruction_data_t));

    data->prefix = mem_read_b(cpu, cpu->PC) >> 4;
    data->flags = mem_read_b(cpu, cpu->PC) & 0x0F;

    data->opcode = mem_read_b(cpu, cpu->PC + 1);

    data->next_byte1 = (cpu->PC + 2 > MEM_E) ? 0 : mem_read_b(cpu, cpu->PC + 2);
    data->next_byte2 = (cpu->PC + 3 > MEM_E) ? 0 : mem_read_b(cpu, cpu->PC + 3);
    data->next_byte3 = (cpu->PC + 4 > MEM_E) ? 0 : mem_read_b(cpu, cpu->PC + 4);

    data->next_word1 = (cpu->PC + 3 > MEM_E) ? 0 : mem_read_w(cpu, cpu->PC + 2);
    data->next_word2 = (cpu->PC + 5 > MEM_E) ? 0 : mem_read_w(cpu, cpu->PC + 4);
    data->next_word3 = (cpu->PC + 7 > MEM_E) ? 0 : mem_read_w(cpu, cpu->PC + 6);

    data->op1_reg = (data->flags) & 1;
    data->op2_reg = (data->flags >> 1) & 1;
    data->op3_reg = (data->flags >> 2) & 1;

    return data;
}

static byte_t reg_or_imm_b(cpu_t *cpu, byte_t value, uint8_t is_reg)
{
    if (is_reg)
    {
        if (value < 16)
        {
            return (byte_t)(cpu->V[value]);
        }
        else
        {
            cpu->error = REGISTER_OVERFLOW;
            return 0x00;
        }
    }
    return value;
}

static word_t reg_or_imm_w(cpu_t *cpu, word_t value, uint8_t is_reg)
{
    if (is_reg)
    {
        if (value < 16)
        {
            return (word_t)(cpu->V[value]);
        }
        else
        {
            cpu->error = REGISTER_OVERFLOW;
            return 0x0000;
        }
    }
    return value;
}

void execute(cpu_t *cpu)
{
    while (1)
    {
        instruction_data_t *data = get_instruction_data(cpu);

        if (cpu->error != 0)
        {
            free(data);
            return;
        }

        if (data->prefix == HALT) return;

        switch (data->prefix)
        {
        case PREF_DATA:
        {
            switch (data->opcode)
            {

            // movb
            case INST_MOVB:
            {
                byte_t operand1 = data->next_byte1;
                byte_t operand2 =
                    reg_or_imm_b(cpu, data->next_byte2, data->op2_reg);
                cpu->V[operand1] = operand2;
                cpu->PC += 4;
                break;
            }

            // movw
            case INST_MOVW:
            {
                word_t operand1 = data->next_word1;
                word_t operand2 =
                    reg_or_imm_w(cpu, data->next_word2, data->op2_reg);
                cpu->V[operand1] = operand2;
                cpu->PC += 6;
                break;
            }

            // strb
            case INST_STRB:
            {
                word_t operand1 = data->next_word1;
                byte_t operand2 = (byte_t)(data->next_word2 >> 8);
                mem_write_b(cpu, operand1, cpu->V[operand2]);
                cpu->PC += 5;
                break;
            }

            // strw
            case INST_STRW:
            {
                word_t operand1 = data->next_word1;
                word_t operand2 = data->next_word2;
                mem_write_w(cpu, operand1, cpu->V[operand2]);
                cpu->PC += 6;
                break;
            }

            // ldrb
            case INST_LDRB:
            {
                byte_t operand1 = data->next_byte1;
                word_t operand2 = (word_t)((data->next_byte2 << 8) | data->next_byte3);
                cpu->V[operand1] = mem_read_b(cpu, operand2);
                cpu->PC += 5;
                break;
            }

            // ldrw
            case INST_LDRW:
            {
                byte_t operand1 = data->next_byte1;
                word_t operand2 = (word_t)((data->next_byte2 << 8) | data->next_byte3);
                cpu->V[operand1] = mem_read_w(cpu, operand2);
                cpu->PC += 5;
                break;
            }

            default:
            {
                cpu->error = UNKNOWN_INSTRUCTION;
                break;
            }

            } // switch end

            break;
        }

        case PREF_ARTM:
        {
            break;
        }

        case PREF_CTRL:
        {
            break;
        }

        case PREF_LGIC:
        {
            break;
        }

        case PREF_STCK:
        {
            break;
        }

        default:
            cpu->error = UNKNOWN_INSTRUCTION;
            return;
        }

        free(data);
    }
}
