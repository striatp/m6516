M6516 is a small microcontroller emulated with C. "M" stands for microcontroller, "65" stands for 65 KiB of memory and "16" stands for 16-bits processor. This is a small project that is actively being worked on by me, it isn't intended to be used by others, but feel free to do so if you want to.

### Microcontroller specification

#### CPU

- 16 registers each of size `word_t` (2 bytes)
- A `byte_t`-typed (1 byte) FLAGS register
- A `word_t`-typed program counter (PC) register
- A memory controller

#### Memory layout

|   From   |    To    | Size (bytes) |                 Role                  |
| :------: | :------: | :----------: | :-----------------------------------: |
| `0x0000` | `0x0FFF` |     4096     | Stack (Grows downwards from `0x0FFF`) |
| `0x1000` | `0x17FF` |     2048     |    ROM (redirected to EEPROM chip)    |
| `0x1800` | `0xF7FF` |    57344     |                  RAM                  |
| `0xF800` | `0xFFFF` |     2048     |                 MMIO                  |
