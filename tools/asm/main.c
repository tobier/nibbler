/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * Usage: asm <input file> <output file>
 * 
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"
#include "error.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_line(Lexer *lx)
{
    Token t = lexer_next_token(lx);

    if (t.type == TOKEN_LABEL) // Line may start with a label
    {
        add_label(lx, &t, address_count);
        t = lexer_next_token(lx);
    }

    if (t.type == TOKEN_END) // End of line, bail early
    {
        return;
    }

    if (t.type != TOKEN_NAME) // Expect an instruction
    {
        error_unexpected(lx, &t, "instruction");
        return;
    }

    const Instr* instr = find_instr(t.name);
    if (!instr)
    {
        error_unknown_instr(lx, &t);
        return;
    }

    if (instr->format != FMT_OPR)
    {
        t = lexer_next_token(lx);

        if (t.type != TOKEN_NUMBER && t.type != TOKEN_NAME)
        {
            error_unexpected(lx, &t, "an operand");
            return;
        }

        // TODO: validate operands
    }

    // Increment the address
    address_count += format_length(instr->format);

    t = lexer_next_token(lx);
    if (t.type != TOKEN_END)
    {
        error_unexpected(lx, &t, "end of line");
    }
}

void assemble_file(const char *filename, FILE *in_file, FILE *out_file)
{
    char line[256];
    size_t line_number = 0;

    // TODO: just parses the file but does nothing
    while(fgets(line, sizeof line, in_file))
    {
        line_number++; // We use a 1-indexed line number
        Lexer lx = { .filename = filename, .line_no = line_number, .start = line, .cursor = line };

        parse_line(&lx);
    }
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "usage: %s <input-file> <output-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *in = fopen(argv[1], "r");
    if (!in)
    {
        fprintf(stderr, "%s: %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    FILE *out = fopen(argv[2], "w+");
    if (!out)
    {
        fprintf(stderr, "%s: %s\n", argv[2], strerror(errno));
        return EXIT_FAILURE;
    }

    assemble_file(argv[1], in, out);

    if (fclose(in))
    {
        fprintf(stderr, "%s: %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    if (fclose(out))
    {
        fprintf(stderr, "%s: %s\n", argv[2], strerror(errno));
        return EXIT_FAILURE;
    }

    return error_count > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}