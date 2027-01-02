/* 
 * asm - assembler for the nibbler 4-bit CPU
 *
 * memory.c - labels and memory handling
 *
 * SPDX-License-Identifier: MIT NON-AI
 * Copyright (c) 2027 Tobias Eriksson
 */

#include "asm.h"
#include "error.h"

#include <stddef.h>
#include <stdio.h>
#include <strings.h>

static Label  labels[MAX_LABELS];
static size_t label_count = 0;

uint16_t address_count = 0;

int format_length(const Format f)
{
    switch (f)
    {
        case FMT_IMM4:
        case FMT_OPR:   return 2;
        case FMT_ABS12:
        case FMT_REL8:  return 4;
    }
    return 0;
}

const Label *find_label(const char *name)
{
    for (size_t i = 0; i < label_count; i++) {
        if (strcasecmp(labels[i].name, name) == 0)
            return &labels[i];
    }
    return NULL;
}

void add_label(const Lexer *lx, const Token *token, int address)
{
    const Label *existing = find_label(token->name);
    if (existing)
    {
        error_label_already_exists(lx, token, existing);
        return;
    }

    if (label_count >= MAX_LABELS)
    {
        error_label_limit_reached(lx, token);
        return;
    }

    Label *label = &labels[label_count++];
    snprintf(label->name, sizeof label->name, "%s", token->name);
    label->address = address;
    label->line_no = lx->line_no;
}