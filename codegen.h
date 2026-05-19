#ifndef CODEGEN_H
#define CODEGEN_H

/* ============================================================
   INTERMEDIATE CODE — STACK MACHINE
   ============================================================ */

typedef enum {
    OP_PUSH_VAR,    /* PUSH_VAR x      push value of variable  */
    OP_PUSH_CONST,  /* PUSH_CONST n    push integer constant   */
    OP_ADD,         /* ADD             pop 2, push sum         */
    OP_MUL,         /* MUL             pop 2, push product     */
    OP_STORE,       /* STORE x         pop, store in x         */
    OP_READ,        /* READ x          readln(x)               */
    OP_WRITE,       /* WRITE x         writeln(x)              */
    OP_COMPARE,     /* COMPARE op      pop 2, push bool result */
    OP_JUMP_FALSE,  /* JUMP_FALSE L    pop, jump if false      */
    OP_JUMP,        /* JUMP L          unconditional jump      */
    OP_LABEL        /* LABEL L         jump target             */
} OpCode;

typedef struct {
    OpCode op;
    char   arg1[64];   /* variable name, constant, or label */
    char   arg2[16];   /* operator for COMPARE              */
} Instruction;

#define MAX_CODE 1000

extern Instruction code[MAX_CODE];
extern int         code_count;
extern int         label_count;

void emit(OpCode op, const char *arg1, const char *arg2);
int  new_label(void);          /* returns a fresh label number  */
void code_print(void);         /* print the generated code      */

#endif
