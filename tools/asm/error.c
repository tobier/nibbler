/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * error.c - error handling functions
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"
#include "error.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

int error_count = 0;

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

    error_count++;
}

void error_name_too_long(const Lexer *lx, const Token *t)
{
    on_error(lx, t->offset, "name too long, can be at most %d characters", TOKEN_NAME_MAX_LENGTH - 1);
}

void error_invalid_number_format(const Lexer *lx, const Token *t)
{
    on_error(lx, t->offset, "invalid number");
}

void error_number_out_of_range(const Lexer *lx, const Token *t)
{
    on_error(lx, t->offset, "number of out range");
}

void error_unknown_instr(const Lexer *lx, const Token *t)
{
    on_error(lx, t->offset, "unknown instruction %s", t->name);
}

void error_label_already_exists(const Lexer *lx, const Token *t, const Label *l)
{
    on_error(lx, t->offset, "label '%s' ($%03X) already defined on line %d", l->name, l->address, l->line_no);
}

void error_label_not_found(const Lexer *lx, const Token *t)
{

}

void error_label_limit_reached(const Lexer *lx, const Token *t)
{

}

void error_unexpected(const Lexer *lx, const Token *t, const char *expected)
{
    if (t->type != TOKEN_ERROR)
        on_error(lx, t->offset, "expected %s", expected);
}