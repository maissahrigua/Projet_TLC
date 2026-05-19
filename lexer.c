#include "parser.h"

/* ============================================================
   GLOBAL LEXER STATE
   ============================================================ */
int  current_token      = 0;
char token_value[MAX_LEN] = "";
int  line_number        = 1;

static FILE *src = NULL;
static int   ch  = ' ';

/* ============================================================
   KEYWORD TABLE  (case-insensitive)
   ============================================================ */
typedef struct { const char *word; int code; } Keyword;

static Keyword keywords[] = {
    {"program", TK_PROGRAM},
    {"var",     TK_VAR    },
    {"begin",   TK_BEGIN  },
    {"end",     TK_END    },
    {"int",     TK_INT    },
    {"if",      TK_IF     },
    {"then",    TK_THEN   },
    {"endif",   TK_ENDIF  },
    {"writeln", TK_WRITELN},
    {"readln",  TK_READLN },
    {NULL, 0}
};

static int kw_match(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

/* ============================================================
   OPEN SOURCE FILE
   ============================================================ */
void lexer_open(const char *filename) {
    src = fopen(filename, "r");
    if (!src) { fprintf(stderr, "Error: cannot open '%s'\n", filename); exit(1); }
    ch = fgetc(src);
}

static void advance(void) {
    if (ch == '\n') line_number++;
    ch = fgetc(src);
}

static void skip_blanks(void) {
    while (ch != EOF && isspace((unsigned char)ch)) advance();
}

/* ============================================================
   NEXT TOKEN
   ============================================================ */
void next_token(void) {
restart:
    skip_blanks();

    if (ch == EOF) { current_token = TK_EOF; return; }

    /* ---- comment  (* ... *) ---- */
    if (ch == '(') {
        advance();
        if (ch == '*') {
            advance();  /* skip '*' */
            while (ch != EOF) {
                if (ch == '*') {
                    advance();
                    if (ch == ')') { advance(); goto restart; }
                } else advance();
            }
            fprintf(stderr, "Error line %d: unterminated comment\n", line_number);
            exit(1);
        }
        /* real left paren */
        current_token = TK_LPAREN;
        return;
    }

    /* ---- identifiers & keywords ---- */
    if (isalpha((unsigned char)ch)) {
        int i = 0;
        while (isalnum((unsigned char)ch) && i < MAX_LEN - 1)
            { token_value[i++] = ch; advance(); }
        token_value[i] = '\0';

        for (int k = 0; keywords[k].word; k++)
            if (kw_match(token_value, keywords[k].word))
                { current_token = keywords[k].code; return; }

        current_token = TK_ID;
        id_insert(token_value);
        return;
    }

    /* ---- numbers ---- */
    if (isdigit((unsigned char)ch)) {
        int i = 0;
        while (isdigit((unsigned char)ch) && i < MAX_LEN - 1)
            { token_value[i++] = ch; advance(); }
        token_value[i] = '\0';
        current_token = TK_NB;
        return;
    }

    /* ---- punctuation & operators ---- */
    switch (ch) {
        case '+': advance(); current_token = TK_PLUS;      return;
        case '*': advance(); current_token = TK_MULT;      return;
        case ';': advance(); current_token = TK_SEMICOLON; return;
        case ',': advance(); current_token = TK_COMMA;     return;
        case ')': advance(); current_token = TK_RPAREN;    return;
        case '.': advance(); current_token = TK_DOT;       return;

        case ':':
            advance();
            if (ch == '=') { advance(); current_token = TK_ASSIGN; }
            else            { current_token = TK_COLON; }
            return;

        case '<':
            advance();
            if      (ch == '=') { advance(); current_token = TK_LE;  }
            else if (ch == '>') { advance(); current_token = TK_NEQ; }
            else                { current_token = TK_LT; }
            return;

        case '>':
            advance();
            if (ch == '=') { advance(); current_token = TK_GE; }
            else            { current_token = TK_GT; }
            return;

        case '=':
            advance();
            if (ch == '=') { advance(); current_token = TK_EQ; }
            else { fprintf(stderr,"Error line %d: unexpected '='\n",line_number); exit(1); }
            return;

        default:
            fprintf(stderr, "Error line %d: unknown character '%c'\n", line_number, ch);
            exit(1);
    }
}
