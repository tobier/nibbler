#pragma once

/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * asm.h - common types for the assembler
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

// Enable to print useful debugging info during development
#define DEV_DEBUG 0

typedef enum
{
    TOKEN_NAME,   // A mnemonic or label reference
    TOKEN_NUMBER, // A number
    TOKEN_END,    // End of a line, or comment
    TOKEN_ERROR   // An error during tokenization
} TokenType;

typedef struct
{
    TokenType type;
    union 
    {
        char text[32];
        int  number;
    };
} Token;

typedef struct {
    const char *start;     /* beginning of the line */
    const char *cursor;    /* current position */
    int         line_no;
} Lexer;

Token lexer_next_token(Lexer *lx);
