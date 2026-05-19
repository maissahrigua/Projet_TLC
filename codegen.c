#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "codegen.h"

Instruction code[MAX_CODE];
int         code_count = 0;
int         label_count = 0;

/* ── emit one instruction ── */
void emit(OpCode op, const char *arg1, const char *arg2) {
    if (code_count >= MAX_CODE) {
        fprintf(stderr, "Error: code buffer full\n");
        exit(1);
    }
    code[code_count].op = op;
    strncpy(code[code_count].arg1, arg1 ? arg1 : "", 63);
    strncpy(code[code_count].arg2, arg2 ? arg2 : "", 15);
    code_count++;
}

/* ── generate a fresh label ── */
int new_label(void) {
    return label_count++;
}

/* ── human-readable opcode name ── */
static const char *op_name(OpCode op) {
    switch (op) {
        case OP_PUSH_VAR:   return "PUSH_VAR  ";
        case OP_PUSH_CONST: return "PUSH_CONST";
        case OP_ADD:        return "ADD       ";
        case OP_MUL:        return "MUL       ";
        case OP_STORE:      return "STORE     ";
        case OP_READ:       return "READ      ";
        case OP_WRITE:      return "WRITE     ";
        case OP_COMPARE:    return "COMPARE   ";
        case OP_JUMP_FALSE: return "JUMP_FALSE";
        case OP_JUMP:       return "JUMP      ";
        case OP_LABEL:      return "LABEL     ";
        default:            return "???       ";
    }
}

/* ── print the full instruction list ── */
void code_print(void) {
    printf("\n========================================\n");
    printf("   INTERMEDIATE CODE (%d instructions)\n", code_count);
    printf("========================================\n");
    for (int i = 0; i < code_count; i++) {
        Instruction *ins = &code[i];
        if (ins->op == OP_LABEL)
            printf("%s%s:\n", ins->arg1, ins->arg2);
        else if (strlen(ins->arg2) > 0)
            printf("  %4d  %s  %s  %s\n", i, op_name(ins->op), ins->arg1, ins->arg2);
        else if (strlen(ins->arg1) > 0)
            printf("  %4d  %s  %s\n", i, op_name(ins->op), ins->arg1);
        else
            printf("  %4d  %s\n", i, op_name(ins->op));
    }
    printf("========================================\n");
}
