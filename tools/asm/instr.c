/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * instr.c - instruction parsing and lookup
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <stddef.h>
#include <strings.h>

#include "asm.h"

// TODO: known so far, update as ISA evolves
static const Instr instrs[] = {
    { "STA",  FMT_ABS12, 0x0, 0 },
    { "LDA",  FMT_ABS12, 0x1, 0 },
    { "STP",  FMT_ABS12, 0x2, 0 },
    { "LDP",  FMT_ABS12, 0x3, 0 },
    { "ADD",  FMT_ABS12, 0x4, 0 },
    { "SUB",  FMT_ABS12, 0x5, 0 },
    { "AND",  FMT_ABS12, 0x6, 0 },
    { "XOR",  FMT_ABS12, 0x7, 0 },
    { "JMP",  FMT_ABS12, 0x8, 0 },
    { "CALL", FMT_ABS12, 0xA, 0 },
    { "CMP",  FMT_ABS12, 0xB, 0 },
    { "LDI",  FMT_IMM4,  0xC, 0 },
    { "ADI",  FMT_IMM4,  0xD, 0 },
    { "CPI",  FMT_IMM4,  0xE, 0 },

    { "BEQ",  FMT_REL8,  0x9, 0x0 },
    { "BNE",  FMT_REL8,  0x9, 0x1 },
    { "BGE",  FMT_REL8,  0x9, 0x2 },
    { "BCS",  FMT_REL8,  0x9, 0x2 },
    { "BLT",  FMT_REL8,  0x9, 0x3 },
    { "BCC",  FMT_REL8,  0x9, 0x3 },
    { "BGT",  FMT_REL8,  0x9, 0x4 },
    { "BLE",  FMT_REL8,  0x9, 0x5 },
    { "BTS",  FMT_REL8,  0x9, 0x6 },
    { "BTC",  FMT_REL8,  0x9, 0x7 },

    { "CLC",  FMT_OPR,   0xF, 0xC },
    { "SEC",  FMT_OPR,   0xF, 0xD },
    { "RET",  FMT_OPR,   0xF, 0xE },
    { "HLT",  FMT_OPR,   0xF, 0xF },
};

const Instr *find_instr(const char *name)
{
    for (size_t i = 0; i < sizeof instrs / sizeof instrs[0]; i++) {
        if (strcasecmp(instrs[i].name, name) == 0)
            return &instrs[i];
    }
    return NULL;
}