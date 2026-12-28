#include <stdio.h>

#include "common/types.h"
#include "hardware/memory/memory.h"
#include "hardware/memory/mmio.h"
#include "hardware/processor/cpu.h"

void mem_write_br(cpu_t *cpu, word_t addr, byte_t data)
{
    cpu->memc->mem_array->bytes[addr] = data;
}

void mem_write_wr(cpu_t *cpu, word_t addr, word_t data)
{
    byte_t upper_b = (byte_t)(data >> 8);
    byte_t lower_b = (byte_t)(data & 0xFF);

    cpu->memc->mem_array->bytes[addr] = upper_b;
    if (addr < MEM_E)
        cpu->memc->mem_array->bytes[addr + 1] = lower_b;
}

static const mmio_region_t *mmio_find_region(const memory_controller_t *memc,
                                             word_t addr)
{
    if (addr < MEM_MMIO_B)
        return _NULL;

    for (word_t i = 0; i < memc->regions_count; i++)
    {
        const mmio_region_t *region = &memc->regions[i];

        if (addr >= region->base_addr &&
            (addr - region->base_addr) < region->size)
        {
            return region;
        }
    }

    return NULL;
}

byte_t mem_read_b(const cpu_t *cpu, word_t addr)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        return cpu->memc->eeprom->bytes[addr - MEM_ROM_B];
    }

    const mmio_region_t *region = mmio_find_region(cpu->memc, addr);

    if (region != _NULL && region->read_b != _NULL)
    {
        return region->read_b(region->device, region->base_addr, addr);
    }

    return cpu->memc->mem_array->bytes[addr];
}

word_t mem_read_w(const cpu_t *cpu, word_t addr)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        byte_t upper_b = cpu->memc->eeprom->bytes[addr - MEM_ROM_B];
        byte_t lower_b = (addr == MEM_ROM_E)
                             ? 0
                             : cpu->memc->eeprom->bytes[addr - MEM_ROM_B + 1];

        return (word_t)((upper_b << 8) | lower_b);
    }

    const mmio_region_t *region = mmio_find_region(cpu->memc, addr);

    if (region != _NULL && region->read_w != _NULL)
    {
        return region->read_w(region->device, region->base_addr, addr);
    }

    byte_t upper_b = cpu->memc->mem_array->bytes[addr];
    byte_t lower_b =
        (addr == MEM_E) ? 0 : cpu->memc->mem_array->bytes[addr + 1];

    return (word_t)((upper_b << 8) | lower_b);
}

void mem_write_b(cpu_t *cpu, word_t addr, byte_t data)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        cpu->exec_error = FORBIDDEN_MEMORY_WRITE;
        return;
    }

    const mmio_region_t *region = mmio_find_region(cpu->memc, addr);

    if (region != _NULL && region->write_b != _NULL)
    {
        region->write_b(region->device, region->base_addr, addr, data);
        // no 'mem_write_b()' here, it should be handled in 'region->write_b'
        // otherwise the data will be overwritten by 'mem_write_b()'
        return;
    }

    cpu->memc->mem_array->bytes[addr] = data;
}

void mem_write_w(cpu_t *cpu, word_t addr, word_t data)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        cpu->exec_error = FORBIDDEN_MEMORY_WRITE;
        return;
    }

    const mmio_region_t *region = mmio_find_region(cpu->memc, addr);

    if (region != _NULL && region->write_w != _NULL)
    {
        region->write_w(region->device, region->base_addr, addr, data);
        return;
    }

    byte_t upper_b = (byte_t)(data >> 8);
    byte_t lower_b = (byte_t)(data & 0xFF);

    cpu->memc->mem_array->bytes[addr] = upper_b;
    if (addr < MEM_E)
        cpu->memc->mem_array->bytes[addr + 1] = lower_b;
}

void mem_reset(cpu_t *cpu)
{
    for (word_t i = 0; i < (MEMORY_SIZE - 1); i++)
    {
        cpu->memc->mem_array->bytes[i] = 0x00;
    }
}
