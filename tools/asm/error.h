#pragma once

/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * error.h - convenient error handling functions
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include <stdbool.h>

#include "asm.h"

extern int error_count;

void error_name_too_long(const Lexer *lx, const Token *tok);

void error_invalid_number_format(const Lexer *lx, const Token *tok);
void error_number_out_of_range(const Lexer *lx, const Token *tok);

void error_unknown_instr(const Lexer *lx, const Token *tok);

void error_unexpected(const Lexer *lx, const Token *tok, const char *expected);