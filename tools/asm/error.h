#pragma once

/*
 * asm - assembler for the nibbler 4-bit CPU
 *
 * error.h - convenient error handling functions
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"

extern int error_count;

void error_name_too_long(const Lexer *lx, const Token *t);

void error_invalid_number_format(const Lexer *lx, const Token *t);
void error_number_out_of_range(const Lexer *lx, const Token *t);

void error_unknown_instr(const Lexer *lx, const Token *t);

void error_label_already_exists(const Lexer *lx, const Token *t, const Label *l);
void error_label_not_found(const Lexer *lx, const Token *t);
void error_label_limit_reached(const Lexer *lx, const Token *t);

void error_unexpected(const Lexer *lx, const Token *t, const char *expected);