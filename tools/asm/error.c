/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * error.c - error handling functions
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"

#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void on_error(const Lexer *lx, int offset, const char *fmt, ...)
{
    va_list args;

    fprintf(stderr, "%s:%d:%d: error: ", lx->filename, lx->line_no, offset + 1);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);

    /* the source line */
    int len = (int)strcspn(lx->start, "\r\n");
    fprintf(stderr, "%5d | %.*s\n", lx->line_no, len, lx->start);

    /* the marker; copying tabs keeps it aligned */
    fputs("      | ", stderr);
    for (int i = 0; i < offset; i++)
        fputc(lx->start[i] == '\t' ? '\t' : ' ', stderr);
    fputs("^\n", stderr);
}

bool error_unexpected(const Lexer *lx, const Token *tok, const char *expected)
{
    if (tok->type != TOKEN_ERROR)
        on_error(lx, tok->offset, "expected %s", expected);
    return false;
}