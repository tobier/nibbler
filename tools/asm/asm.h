#pragma once

/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * asm.h - common types for the assembler
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <stdint.h>

#pragma region Lexer

typedef enum
{
    TOKEN_LABEL,  // A named label
    TOKEN_NAME,   // A mnemonic or label reference
    TOKEN_NUMBER, // A number
    TOKEN_END,    // End of a line, or comment
    TOKEN_ERROR   // An error during tokenization
} TokenType;

#define TOKEN_NAME_MAX_LENGTH 32

typedef struct
{
    TokenType type;
    int       offset;
    union 
    {
        char name[TOKEN_NAME_MAX_LENGTH];
        int  number;
    };
} Token;

typedef struct
{
    const char *filename;    // the file we're assembling
    int         line_no;     // the line number
    const char *start;       // beginning of the line
    const char *cursor;      // current position
} Lexer;

Token lexer_next_token(Lexer *lx);

#pragma endregion

#pragma region Instructions

typedef enum
{
    FMT_ABS12,    // opcode, 3 address nibbles
    FMT_IMM4,     // opcode, nibble value
    FMT_REL8,     // opcode, condition, 2 offset nibbles
    FMT_OPR,      // opcode, sub-op
} Format;

typedef struct
{
    const char *name;
    Format      format;
    uint8_t     opcode;
    uint8_t     sub;      // branch condition or sub-op, otherwise 0
} Instr;

const Instr *find_instr(const char *name);

#pragma endregion

#pragma region Memory

extern uint16_t address_count;

int format_length(const Format f);

#define MAX_LABELS 512

typedef struct
{
    char name[TOKEN_NAME_MAX_LENGTH];
    int  address;
    int  line_no;
} Label;

const Label *find_label(const char *name);
void add_label(const Lexer *lx, const Token *token, int address);

#pragma endregion