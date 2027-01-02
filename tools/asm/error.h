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

bool error_unexpected(const Lexer *lx, const Token *tok, const char *expected);