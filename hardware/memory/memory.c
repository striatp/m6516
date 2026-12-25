#include <stdio.h>

#include "common/types.h"
#include "hardware/memory/memory.h"
#include "hardware/memory/mmio.h"

byte_t mem_read_br(const memory_controller_t *memc, word_t addr)
{
    return memc->mem_array->bytes[addr];
}

word_t mem_read_wr(const memory_controller_t *memc, word_t addr)
{
    byte_t upper_b = mem_read_br(memc, addr);
    byte_t lower_b = (addr == MEM_E) ? 0 : mem_read_br(memc, addr + 1);

    return (word_t)((upper_b << 8) | lower_b);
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

byte_t mem_read_b(const memory_controller_t *memc, word_t addr)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        return memc->eeprom->bytes[addr - MEM_ROM_B];
    }

    const mmio_region_t *region = mmio_find_region(memc, addr);

    if (region != _NULL && region->read_b != _NULL)
    {
        return region->read_b(region->device, region->base_addr, addr);
    }

    return memc->mem_array->bytes[addr];
}

word_t mem_read_w(const memory_controller_t *memc, word_t addr)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        byte_t upper_b = memc->eeprom->bytes[addr - MEM_ROM_B];
        byte_t lower_b =
            (addr == MEM_ROM_E) ? 0 : memc->eeprom->bytes[addr - MEM_ROM_B + 1];

        return (word_t)((upper_b << 8) | lower_b);
    }

    const mmio_region_t *region = mmio_find_region(memc, addr);

    if (region != _NULL && region->read_w != _NULL)
    {
        return region->read_w(region->device, region->base_addr, addr);
    }

    byte_t upper_b = memc->mem_array->bytes[addr];
    byte_t lower_b = (addr == MEM_E) ? 0 : memc->mem_array->bytes[addr + 1];

    return (word_t)((upper_b << 8) | lower_b);
}

void mem_write_b(memory_controller_t *memc, word_t addr, byte_t data)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        return;
    }

    const mmio_region_t *region = mmio_find_region(memc, addr);

    if (region != _NULL && region->write_b != _NULL)
    {
        region->write_b(region->device, region->base_addr, addr, data);
        return;
    }

    memc->mem_array->bytes[addr] = data;
}

void mem_write_w(memory_controller_t *memc, word_t addr, word_t data)
{
    if (addr >= MEM_ROM_B && addr <= MEM_ROM_E)
    {
        return;
    }

    const mmio_region_t *region = mmio_find_region(memc, addr);

    if (region != _NULL && region->write_w != _NULL)
    {
        region->write_w(region->device, region->base_addr, addr, data);
        return;
    }

    byte_t upper_b = (byte_t)(data >> 8);
    byte_t lower_b = (byte_t)(data & 0xFF);

    memc->mem_array->bytes[addr] = upper_b;
    if (addr < MEM_E)
        memc->mem_array->bytes[addr + 1] = lower_b;
}

void mem_reset(memory_controller_t *memc)
{
    for (word_t i = 0; i < (MEMORY_SIZE - 1); i++)
    {
        memc->mem_array->bytes[i] = 0x00;
    }
}
