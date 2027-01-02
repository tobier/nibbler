/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * Usage: asm <input file> <output file>
 * 
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "asm.h"
#include "error.h"

bool parse_line(Lexer *lx)
{
    Token token = lexer_next_token(lx);

    if (token.type == TOKEN_LABEL) // Line may start with a label
    {
        // TODO: save label
        token = lexer_next_token(lx);
    }

    if (token.type == TOKEN_END) // End of line, bail early
    {
        return true;
    }

    if (token.type != TOKEN_TEXT) // Expect an instruction
    {
        error_unexpected(lx, &token, "instruction");
        return false;
    }

    return true;
}

size_t assemble_file(const char *filename, FILE *in_file, FILE *out_file)
{
    char line[256];
    size_t line_number = 0;
    size_t error_count = 0;

    // TODO: just parses the file but does nothing
    while(fgets(line, sizeof line, in_file))
    {
        line_number++; // We use a 1-indexed line number
        Lexer lx = { .filename = filename, .line_no = line_number, .start = line, .cursor = line };

        if (!parse_line(&lx)) // TODO: needs a program state ?
        {
            error_count++;
        }
    }

    return error_count;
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

    // TODO: proper error handling
    size_t error_count = assemble_file(argv[1], in, out);
    if (error_count > 0)
    {
        fprintf(stderr, "%s: %s\n", argv[1], "There were errors assembling the file");
    }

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