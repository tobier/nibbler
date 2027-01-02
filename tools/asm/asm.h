#pragma once

/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * asm.h - common types for the assembler
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#pragma region Lexer

typedef enum
{
    TOKEN_LABEL,  // A named label
    TOKEN_NAME,   // A mnemonic or label reference
    TOKEN_NUMBER, // A number
    TOKEN_END,    // End of a line, or comment
    TOKEN_ERROR   // An error during tokenization
} TokenType;

#define TOKEN_TEXT_MAX_LENGTH 32

typedef struct
{
    TokenType type;
    int       offset;
    union 
    {
        char text[TOKEN_TEXT_MAX_LENGTH];
        int  number;
    };
} Token;

typedef struct {
    const char *filename;    /* the file we're assembling */
    int         line_no;      /* the line number */
    const char *start;       /* beginning of the line */
    const char *cursor;      /* current position */
} Lexer;

Token lexer_next_token(Lexer *lx);

#pragma endregion
