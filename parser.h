#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================
   TOKEN CODES  (Part I.1)
   ============================================================ */
#define TK_EOF        0

/* Keywords */
#define TK_PROGRAM    1
#define TK_VAR        2
#define TK_BEGIN      3
#define TK_END        4
#define TK_INT        5
#define TK_IF         6
#define TK_THEN       7
#define TK_ENDIF      8
#define TK_WRITELN    9
#define TK_READLN     10

/* Identifiers & Numbers */
#define TK_ID         11
#define TK_NB         12

/* Arithmetic operators */
#define TK_PLUS       13
#define TK_MULT       14

/* Relational operators */
#define TK_EQ         15   /* == */
#define TK_NEQ        16   /* <> */
#define TK_LT         17   /* <  */
#define TK_LE         18   /* <= */
#define TK_GT         19   /* >  */
#define TK_GE         20   /* >= */

/* Punctuation */
#define TK_ASSIGN     21   /* := */
#define TK_SEMICOLON  22   /* ;  */
#define TK_COLON      23   /* :  */
#define TK_COMMA      24   /* ,  */
#define TK_LPAREN     25   /* (  */
#define TK_RPAREN     26   /* )  */
#define TK_DOT        27   /* .  */

/* ============================================================
   IDENTIFIER TABLE
   ============================================================ */
#define MAX_IDS   200
#define MAX_LEN   64

typedef struct {
    char name[MAX_LEN];
    int  index;           /* position in the table */
} IdEntry;

extern IdEntry id_table[MAX_IDS];
extern int     id_count;

int  id_lookup(const char *name);   /* returns index or -1 */
int  id_insert(const char *name);   /* returns index       */
void id_print(void);

/* ============================================================
   SYMBOL TABLE
   ============================================================ */
#define TYPE_INT    1
#define TYPE_UNDEF  0

typedef struct {
    char name[MAX_LEN];
    int  type;            /* TYPE_INT or TYPE_UNDEF */
    int  declared;        /* 1 = declared via var   */
} SymEntry;

extern SymEntry sym_table[MAX_IDS];
extern int      sym_count;

int  sym_lookup(const char *name);
int  sym_insert(const char *name, int type);
void sym_print(void);

/* ============================================================
   LEXER interface
   ============================================================ */
extern int   current_token;
extern char  token_value[MAX_LEN];   /* for TK_ID / TK_NB */
extern int   line_number;

void next_token(void);   /* advance to next token */

/* ============================================================
   PARSER  (recursive descent — grammar G')
   ============================================================ */
void parse_P(void);
void parse_Dcl(void);
void parse_Liste_id(void);
void parse_Liste_id_prime(void);
void parse_Liste_inst(void);
void parse_Liste_inst_prime(void);
void parse_I(void);
void parse_C(void);
void parse_Exp(void);
void parse_Exp_prime(void);

/* ============================================================
   UTILITIES
   ============================================================ */
void error(const char *msg);
void match(int expected_token);
const char *token_name(int tk);

#endif /* PARSER_H */
