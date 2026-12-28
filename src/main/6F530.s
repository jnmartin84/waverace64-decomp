/*
 * MIO0 decompressor (hand-written assembly).
 *
 * void func_800B4D30(u8 *src, u8 *dst);
 *
 * Header: 0x0 "MIO0", 0x4 decompressed size, 0x8 offset of the back references,
 * 0xC offset of the literal bytes. A stream of flag bits follows the header, highest bit
 * first: 1 copies one literal byte, 0 copies (reference >> 12) + 3 bytes from
 * (reference & 0xFFF) + 1 bytes behind the output.
 */
#include "sys/asm.h"
#include "sys/regdef.h"

/* a0: flag words, a1: output */
#define bitsLeft    a2
#define refs        a3
#define flags       t0
#define from        t1  /* also the sign test of the flag word */
#define data        t2
#define count       t3
#define outEnd      t8
#define literals    t9

.text
LEAF(func_800B4D30)
    lw      refs, 8(a0)
    lw      literals, 12(a0)
    lw      outEnd, 4(a0)
    add     refs, refs, a0
    add     literals, literals, a0
    move    bitsLeft, zero
    addi    a0, a0, 16
    add     outEnd, outEnd, a1

nextbit:
    bnez    bitsLeft, testbit
    lw      flags, 0(a0)
    li      bitsLeft, 32
    addi    a0, a0, 4

testbit:
    slt     t1, flags, zero
    beqz    t1, reference

    lb      data, 0(literals)
    addi    literals, literals, 1
    addi    a1, a1, 1
    sb      data, -1(a1)
    b       advance

reference:
    lhu     data, 0(refs)
    addi    refs, refs, 2
    srl     count, data, 12
    andi    data, data, 0xFFF
    sub     from, a1, data
    addi    count, count, 3
copy:
    lb      data, -1(from)
    addi    count, count, -1
    addi    from, from, 1
    addi    a1, a1, 1
    sb      data, -1(a1)
    bnez    count, copy

advance:
    sll     flags, flags, 1
    addi    bitsLeft, bitsLeft, -1
    bne     a1, outEnd, nextbit
    j       ra
END(func_800B4D30)
