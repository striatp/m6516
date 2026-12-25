#ifndef HARDWARE_MEMORY_MMIO_H
#define HARDWARE_MEMORY_MMIO_H

#include "common/types.h"

typedef byte_t (*mmio_read_b_fn)(const void *device, word_t base_addr,
                                 word_t addr);

typedef word_t (*mmio_read_w_fn)(const void *device, word_t base_addr,
                                 word_t addr);

typedef void (*mmio_write_b_fn)(void *device, word_t base_addr, word_t addr,
                                byte_t data);

typedef void (*mmio_write_w_fn)(void *device, word_t base_addr, word_t addr,
                                word_t data);

typedef struct MMIORegion
{
    word_t base_addr;
    word_t size;

    void *device;

    mmio_read_b_fn read_b;
    mmio_write_b_fn write_b;

    mmio_read_w_fn read_w;
    mmio_write_w_fn write_w;
} mmio_region_t;

#endif // HARDWARE_MEMORY_MMIO_H
