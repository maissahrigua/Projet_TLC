#include "parser.h"
#include "codegen.h"

/* ============================================================
   UTILITIES
   ============================================================ */
const char *token_name(int tk) {
    switch (tk) {
        case TK_EOF:       return "EOF";
        case TK_PROGRAM:   return "program";
        case TK_VAR:       return "var";
        case TK_BEGIN:     return "begin";
        case TK_END:       return "end";
        case TK_INT:       return "int";
        case TK_IF:        return "if";
        case TK_THEN:      return "then";
        case TK_ENDIF:     return "endif";
        case TK_WRITELN:   return "writeln";
        case TK_READLN:    return "readln";
        case TK_ID:        return "id";
        case TK_NB:        return "nb";
        case TK_PLUS:      return "+";
        case TK_MULT:      return "*";
        case TK_EQ:        return "==";
        case TK_NEQ:       return "<>";
        case TK_LT:        return "<";
        case TK_LE:        return "<=";
        case TK_GT:        return ">";
        case TK_GE:        return ">=";
        case TK_ASSIGN:    return ":=";
        case TK_SEMICOLON: return ";";
        case TK_COLON:     return ":";
        case TK_COMMA:     return ",";
        case TK_LPAREN:    return "(";
        case TK_RPAREN:    return ")";
        case TK_DOT:       return ".";
        default:           return "UNKNOWN";
    }
}

void error(const char *msg) {
    fprintf(stderr, "\n[Error] Line %d: %s\n", line_number, msg);
    fprintf(stderr, "  Current token: %s", token_name(current_token));
    if (current_token == TK_ID || current_token == TK_NB)
        fprintf(stderr, " ('%s')", token_value);
    fprintf(stderr, "\n");
    exit(1);
}

void match(int expected) {
    if (current_token == expected) {
        next_token();
    } else {
        char buf[256];
        snprintf(buf, sizeof(buf),
                 "expected '%s' but got '%s'",
                 token_name(expected), token_name(current_token));
        error(buf);
    }
}

/* ============================================================
   SEMANTIC CHECK — variable must be declared
   ============================================================ */
static void check_declared(const char *name) {
    if (sym_lookup(name) == -1) {
        char buf[128];
        snprintf(buf, sizeof(buf),
                 "[Semantic] variable '%s' used but not declared", name);
        error(buf);
    }
}

/* ============================================================
   GRAMMAR G' — PARSER + CODE GENERATION
   ============================================================ */

/* ── P → program id ; Dcl Begin Liste_inst End . ── */
void parse_P(void) {
    match(TK_PROGRAM);
    match(TK_ID);
    match(TK_SEMICOLON);
    parse_Dcl();
    match(TK_BEGIN);
    parse_Liste_inst();
    match(TK_END);
    match(TK_DOT);
}

/* ── Dcl → var Liste_id : int ; ── */
void parse_Dcl(void) {
    match(TK_VAR);
    parse_Liste_id();
    match(TK_COLON);
    match(TK_INT);
    match(TK_SEMICOLON);
}

/* ── Liste_id → id Liste_id' ── */
void parse_Liste_id(void) {
    if (current_token != TK_ID)
        error("expected identifier in variable list");
    /* SEMANTIC: insert into symbol table with type int */
    sym_insert(token_value, TYPE_INT);
    match(TK_ID);
    parse_Liste_id_prime();
}

/* ── Liste_id' → , id Liste_id' | ε ── */
void parse_Liste_id_prime(void) {
    if (current_token == TK_COMMA) {
        match(TK_COMMA);
        if (current_token != TK_ID)
            error("expected identifier after ','");
        /* SEMANTIC: each declared variable gets type int */
        sym_insert(token_value, TYPE_INT);
        match(TK_ID);
        parse_Liste_id_prime();
    }
}

/* ── helper ── */
static int is_start_of_I(void) {
    return current_token == TK_ID      ||
           current_token == TK_WRITELN ||
           current_token == TK_READLN  ||
           current_token == TK_IF;
}

/* ── Liste_inst → I Liste_inst' ── */
void parse_Liste_inst(void) {
    if (!is_start_of_I())
        error("expected an instruction");
    parse_I();
    parse_Liste_inst_prime();
}

/* ── Liste_inst' → I Liste_inst' | ε ── */
void parse_Liste_inst_prime(void) {
    if (is_start_of_I()) {
        parse_I();
        parse_Liste_inst_prime();
    }
}

/* ── I → id := Exp ;
        | writeln ( id ) ;
        | readln  ( id ) ;
        | if C then Liste_inst Endif       ── */
void parse_I(void) {

    if (current_token == TK_ID) {
        /* SEMANTIC: check variable is declared */
        check_declared(token_value);
        char varname[MAX_LEN];
        strncpy(varname, token_value, MAX_LEN - 1);

        match(TK_ID);
        match(TK_ASSIGN);

        /* generate code for expression — result ends up on top of stack */
        parse_Exp();

        /* CODEGEN: store top of stack into variable */
        emit(OP_STORE, varname, NULL);
        match(TK_SEMICOLON);

    } else if (current_token == TK_WRITELN) {
        match(TK_WRITELN);
        match(TK_LPAREN);
        /* SEMANTIC: check declared */
        check_declared(token_value);
        char varname[MAX_LEN];
        strncpy(varname, token_value, MAX_LEN - 1);
        match(TK_ID);
        match(TK_RPAREN);
        match(TK_SEMICOLON);
        /* CODEGEN */
        emit(OP_WRITE, varname, NULL);

    } else if (current_token == TK_READLN) {
        match(TK_READLN);
        match(TK_LPAREN);
        /* SEMANTIC: check declared */
        check_declared(token_value);
        char varname[MAX_LEN];
        strncpy(varname, token_value, MAX_LEN - 1);
        match(TK_ID);
        match(TK_RPAREN);
        match(TK_SEMICOLON);
        /* CODEGEN */
        emit(OP_READ, varname, NULL);

    } else if (current_token == TK_IF) {
        match(TK_IF);

        /* CODEGEN: generate a fresh label for the jump target */
        int lbl = new_label();
        char lbl_str[16];
        snprintf(lbl_str, sizeof(lbl_str), "L%d", lbl);

        /* parse condition — emits COMPARE on the stack */
        parse_C();

        /* CODEGEN: if condition false, jump past the body */
        emit(OP_JUMP_FALSE, lbl_str, NULL);

        match(TK_THEN);
        parse_Liste_inst();
        match(TK_ENDIF);

        /* CODEGEN: place the label here */
        emit(OP_LABEL, lbl_str, NULL);

    } else {
        error("unknown instruction");
    }
}

/* ── C → Exp oprel Exp ── */
void parse_C(void) {
    parse_Exp();

    /* save the operator for COMPARE instruction */
    const char *op_str = NULL;
    if      (current_token == TK_EQ)  op_str = "==";
    else if (current_token == TK_NEQ) op_str = "<>";
    else if (current_token == TK_LT)  op_str = "<";
    else if (current_token == TK_LE)  op_str = "<=";
    else if (current_token == TK_GT)  op_str = ">";
    else if (current_token == TK_GE)  op_str = ">=";
    else error("expected relational operator");

    next_token();   /* consume the operator */
    parse_Exp();

    /* CODEGEN: compare top two values on stack */
    emit(OP_COMPARE, op_str, NULL);
}

/* ── Exp → id Exp' | nb Exp' | ( Exp ) Exp' ── */
void parse_Exp(void) {
    if (current_token == TK_ID) {
        /* SEMANTIC: must be declared */
        check_declared(token_value);
        /* CODEGEN: push variable's value */
        emit(OP_PUSH_VAR, token_value, NULL);
        match(TK_ID);
        parse_Exp_prime();

    } else if (current_token == TK_NB) {
        /* CODEGEN: push integer constant */
        emit(OP_PUSH_CONST, token_value, NULL);
        match(TK_NB);
        parse_Exp_prime();

    } else if (current_token == TK_LPAREN) {
        match(TK_LPAREN);
        parse_Exp();
        match(TK_RPAREN);
        parse_Exp_prime();

    } else {
        error("expected id, number, or '(' in expression");
    }
}

/* ── Exp' → oparith Exp Exp' | ε ── */
void parse_Exp_prime(void) {
    if (current_token == TK_PLUS) {
        next_token();
        parse_Exp();
        /* CODEGEN: both operands are on stack → add them */
        emit(OP_ADD, NULL, NULL);
        parse_Exp_prime();

    } else if (current_token == TK_MULT) {
        next_token();
        parse_Exp();
        /* CODEGEN: both operands are on stack → multiply */
        emit(OP_MUL, NULL, NULL);
        parse_Exp_prime();
    }
    /* else ε */
}
