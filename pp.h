#ifndef PP_H
#define PP_H

#include <stdio.h>

#define MAX_ROWS   100
#define MAX_COLS   20
#define NAME_LEN   9
#define MAX_TABLES 20

struct ParseTable {
    char directive[10];
    char tablename[NAME_LEN];
    char colnames[MAX_COLS][NAME_LEN];
    char oper[5];
    int  ncolnames;
    int  nrows;
    int  ncols;
    char filename[64];
    char value[32];
};

struct TableInfo {
    char name[NAME_LEN];
    int  nrows;
    int  ncols;
    char cols[MAX_COLS][NAME_LEN];
};

int parse_line(const char *line, struct ParseTable *pt);

int register_table(const struct ParseTable *pt);
struct TableInfo *find_table(const char *name);
int col_index(const char *table, const char *col);

void gen_int(FILE *out, const struct ParseTable *pt);
void gen_read(FILE *out, const struct ParseTable *pt);
void gen_print(FILE *out, const struct ParseTable *pt);
void gen_init(FILE *out, const struct ParseTable *pt);

void gen_arith(FILE *out, const struct ParseTable *pt);
void gen_colsum(FILE *out, const struct ParseTable *pt);
void gen_colaver(FILE *out, const struct ParseTable *pt);

#endif
