
/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * lexer.c - tokenizes an input line
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"
#include "error.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: Fix current limitations
// - Doesn't accept anything than base 10 numbers
Token lexer_next_token(Lexer *lx)
{
    const char *p = lx->cursor;
    Token token = { .type = TOKEN_ERROR };

    while ((*p == ' ') || (*p == '\t'))
        p++; // Skip whitespaces

    token.offset = (size_t)(p - lx->start); // Save the position of the token

    // Whitespace, newlines or start of comment
    if (*p == '\0' || *p == '\n' || *p == '\r' || *p == ';')
    {
        token.type = TOKEN_END; // EOS, newline or comment
    }
    // Text, either an mnemonic, label or label reference
    else if (isalpha((unsigned char)*p))
    {
        const char *start = p;
        while (isalnum((unsigned char)*p) || *p == '_')
            p++;
        
        size_t len = (size_t)(p - start);
        if (len >= sizeof token.name)
        {
            error_name_too_long(lx, &token);
        } 
        else
        {
            memcpy(token.name, start, len);
            token.name[len] = '\0';
            token.type = TOKEN_NAME;

            if (*p == ':') // Is the text a label declaration?
            {
                token.type = TOKEN_LABEL;
                p++;
            }
        }
    }
    // Decimal numbers, with a leading minus for negative
    else if (isdigit((unsigned char)*p) || (*p == '-' && isdigit((unsigned char)p[1])))
    {
        const char *digits = (*p == '-') ? p + 1 : p;
        int base = 10; // TODO: support hex and binary
        
        char *end;
        long value = strtol(digits, &end, base);

        if (end == p)
        {
            error_invalid_number_format(lx, &token);
        }
        else if (errno == ERANGE || value < INT_MIN || value > INT_MAX)
        {
            error_number_out_of_range(lx, &token);
        } 
        else
        {
            token.type = TOKEN_NUMBER;
            token.number = (int)value;
        }

        p = end; // Continue next token after the parsed number
    }

    lx->cursor = p;
    return token;
}