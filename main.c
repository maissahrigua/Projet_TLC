#include "parser.h"
#include "codegen.h"

void lexer_open(const char *filename);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source_file>\n", argv[0]);
        return 1;
    }

    printf("============================================\n");
    printf("  Mini Compilateur — ING3 2025-2026\n");
    printf("  Source file : %s\n", argv[1]);
    printf("============================================\n\n");

    lexer_open(argv[1]);
    next_token();
    parse_P();

    printf("\n>>> Syntactic analysis  : OK\n");
    printf(">>> Semantic checks     : OK\n");

    id_print();
    sym_print();
    code_print();

    return 0;
}
