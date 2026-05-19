#include "parser.h"

/* ============================================================
   IDENTIFIER TABLE
   ============================================================ */
IdEntry id_table[MAX_IDS];
int     id_count = 0;

/* Returns the index of 'name' in the table, or -1 if not found */
int id_lookup(const char *name) {
    for (int i = 0; i < id_count; i++)
        if (strcmp(id_table[i].name, name) == 0)
            return i;
    return -1;
}

/* Inserts 'name' if not present; returns its index */
int id_insert(const char *name) {
    int idx = id_lookup(name);
    if (idx != -1) return idx;          /* already exists */
    if (id_count >= MAX_IDS) {
        fprintf(stderr, "Error: identifier table full\n");
        exit(1);
    }
    strncpy(id_table[id_count].name, name, MAX_LEN - 1);
    id_table[id_count].index = id_count;
    return id_count++;
}

/* Print the identifier table */
void id_print(void) {
    printf("\n========================================\n");
    printf("        IDENTIFIER TABLE (%d entries)\n", id_count);
    printf("========================================\n");
    printf("  %-5s  %-20s\n", "Index", "Name");
    printf("  %-5s  %-20s\n", "-----", "--------------------");
    for (int i = 0; i < id_count; i++)
        printf("  %-5d  %-20s\n", id_table[i].index, id_table[i].name);
    printf("========================================\n");
}

/* ============================================================
   SYMBOL TABLE
   ============================================================ */
SymEntry sym_table[MAX_IDS];
int      sym_count = 0;

/* Returns index of 'name' in symbol table, or -1 */
int sym_lookup(const char *name) {
    for (int i = 0; i < sym_count; i++)
        if (strcmp(sym_table[i].name, name) == 0)
            return i;
    return -1;
}

/* Inserts 'name' with given type; returns index */
int sym_insert(const char *name, int type) {
    int idx = sym_lookup(name);
    if (idx != -1) {
        /* already declared — semantic error */
        fprintf(stderr,
                "Semantic error: variable '%s' declared more than once\n",
                name);
        exit(1);
    }
    if (sym_count >= MAX_IDS) {
        fprintf(stderr, "Error: symbol table full\n");
        exit(1);
    }
    strncpy(sym_table[sym_count].name, name, MAX_LEN - 1);
    sym_table[sym_count].type     = type;
    sym_table[sym_count].declared = 1;
    return sym_count++;
}

/* Print the symbol table */
void sym_print(void) {
    printf("\n========================================\n");
    printf("        SYMBOL TABLE (%d entries)\n", sym_count);
    printf("========================================\n");
    printf("  %-5s  %-20s  %-10s\n", "Index", "Name", "Type");
    printf("  %-5s  %-20s  %-10s\n", "-----", "--------------------", "----------");
    for (int i = 0; i < sym_count; i++) {
        const char *type_str = (sym_table[i].type == TYPE_INT) ? "int" : "undef";
        printf("  %-5d  %-20s  %-10s\n", i, sym_table[i].name, type_str);
    }
    printf("========================================\n");
}
