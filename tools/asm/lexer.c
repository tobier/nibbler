
/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * lexer.c - tokenizes an input line
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asm.h"

#if DEV_DEBUG
static const char *const token_names[] = 
{
    [TOKEN_LABEL]  = "LABEL",
    [TOKEN_TEXT]   = "TEXT",
    [TOKEN_NUMBER] = "NUMBER",
    [TOKEN_END]    = "END",
    [TOKEN_ERROR]  = "ERROR",
};

void debug_print_token(Token token, int line, int col)
{
    fprintf(stderr, "[LEXER] %d:%d - %s", line, col, token_names[token.type]);

    switch (token.type) {
    case TOKEN_NUMBER:
        fprintf(stderr, " (%d)", token.number);
        break;
    case TOKEN_LABEL:
    case TOKEN_TEXT:
        fprintf(stderr, " (%s)", token.text);
        break;
    default:
        break;
    }

    fputc('\n', stderr);
}
#endif

// TODO: Fix current limitations
// - Doesn't accept labels ("label:")
// - Doesn't accept anything than base 10 numbers
Token lexer_next_token(Lexer *lx)
{
    const char *p = lx->cursor;
    Token token = { .type = TOKEN_ERROR };

    while ((*p == ' ') || (*p == '\t'))
        p++; // Skip whitespaces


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
        if (len >= sizeof token.text)
        {
            token.type = TOKEN_ERROR; // Text is too long
        } 
        else
        {
            memcpy(token.text, start, len);
            token.text[len] = '\0';
            token.type = TOKEN_TEXT;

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

        token.type = TOKEN_NUMBER;
        token.number = (int)value;

        p = end; // Continue next token after the parsed number
    }

#if DEV_DEBUG
    int offset = (int)(p - lx->start) + 1;
    debug_print_token(token, lx->line_no, offset);
#endif

    lx->cursor = p;
    return token;
}