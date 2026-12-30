#ifndef HARDWARE_PROCESSOR_ISA_H
#define HARDWARE_PROCESSOR_ISA_H

#define PREF_DATA 0x01
    #define INST_MOVB 0x01 // movb %X, [%Y|$Y]
    #define INST_MOVW 0x02 // movw %X, [%Y|$Y]
    #define INST_STRB 0x03 // strb $X, %Y
    #define INST_STRW 0x04 // strw $X, %Y
    #define INST_LDRB 0x05 // ldrb %X, $Y
    #define INST_LDRW 0x06 // ldrw %X, $Y
#define PREF_ARTM 0x02
    #define INST_ADDB 0x01 // addb %X, [%Y|$Y]
    #define INST_ADDW 0x02 // addw %X, [%Y|$Y]
    #define INST_SUBB 0x03 // subb %X, [%Y|$Y]
    #define INST_SUBW 0x04 // subw %X, [%Y|$Y]
    #define INST_MULB 0x05 // mulb %X, [%Y|$Y]
    #define INST_MULW 0x06 // mulw %X, [%Y|$Y]
    #define INST_DIVB 0x07 // divb %X, [%Y|$Y]
    #define INST_DIVW 0x08 // divw %X, [%Y|$Y]
    #define INST_MODB 0x09 // modb %X, [%Y|$Y]
    #define INST_MODW 0x0A // modw %X, [%Y|$Y]
    #define INST_INCB 0x0B // incb %X
    #define INST_INCW 0x0C // incw %X
    #define INST_DECB 0x0D // decb %X
    #define INST_DECW 0x0E // decw %X
#define PREF_CTRL 0x03
    #define INST_TSTB 0x01 // tstb [%X|$X], [%Y|$Y]
    #define INST_TSTW 0x02 // tstw [%X|$X], [%Y|$Y]
    #define INST_CMPB 0x03 // cmpb [%X|$X], [%Y|$Y]
    #define INST_CMPW 0x04 // cmpw [%X|$X], [%Y|$Y]
    #define INST_JMP  0x05 // jmp  $X
    #define INST_JE   0x06 // je   $X
    #define INST_JNE  0x07 // jne  $X
    #define INST_JG   0x08 // jg   $X
    #define INST_JGE  0x09 // jge  $X
    #define INST_JA   0x0A // ja   $X
    #define INST_JAE  0x0B // jae  $X
    #define INST_JL   0x0C // jl   $X
    #define INST_JLE  0x0D // jle  $X
    #define INST_JB   0x0E // jb   $X
    #define INST_JBE  0x0F // jbe  $X
    #define INST_JZ   0x10 // jz   $X
    #define INST_JNZ  0x11 // jnz  $X
    #define INST_JS   0x12 // js   $X
    #define INST_JNS  0x13 // jns  $X
    #define INST_JC   0x14 // jc   $X
    #define INST_JNC  0x15 // jnc  $X
    #define INST_JO   0x16 // jo   $X
    #define INST_JNO  0x17 // jno  $X
    #define INST_NOP  0x18 // nop
#define PREF_LGIC 0x04
    #define INST_ANDB 0x01 // andb %X, [%Y|$Y]
    #define INST_ANDW 0x02 // andw %X, [%Y|$Y]
    #define INST_ORB  0x03 // orb  %X, [%Y|$Y]
    #define INST_ORW  0x04 // orw  %X, [%Y|$Y]
    #define INST_XORB 0x05 // xorb %X, [%Y|$Y]
    #define INST_XORW 0x06 // xorw %X, [%Y|$Y]
    #define INST_NORB 0x07 // norb %X, [%Y|$Y]
    #define INST_NORW 0x08 // norw %X, [%Y|$Y]
#define PREF_STCK 0x05
    #define INST_PSHB 0x01 // pshb %X
    #define INST_PSHW 0x02 // pshw %X
    #define INST_POPB 0x03 // popb %X
    #define INST_POPW 0x04 // popw %X
#define HALT 0xFF

#endif // HARDWARE_PROCESSOR_ISA_H
