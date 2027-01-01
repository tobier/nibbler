/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * Usage: asm <input file> <output file>
 * 
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "asm.h"

int assemble_file(FILE *in_file, FILE *out_file)
{
    char line[256];
    int line_no = 0;

    // TODO: just tokenizes the file but does nothing
    while(fgets(line, sizeof line, in_file))
    {
        line_no++;

#if DEV_DEBUG
        fprintf(stderr, "[DEBUG] main NEW LINE %d: %.*s\n", line_no, (int)strcspn(line, "\r\n"), line);
#endif

        Lexer lx = { .start = line, .cursor = line, .line_no = line_no };
        Token token;

        do {
            token = lexer_next_token(&lx);
        } while (token.type != TOKEN_END && token.type != TOKEN_ERROR);

#if DEV_DEBUG
        fprintf(stderr, "[DEBUG] main END LINE %d\n", line_no);
#endif
    }

    return -1;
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
    int error = assemble_file(in, out);
    if (error)
    {
        fprintf(stderr, "%s: %s\n", argv[1], "failed to assemble file");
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

    return EXIT_SUCCESS;
}