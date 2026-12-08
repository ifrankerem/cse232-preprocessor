#include <stddef.h>
#include "pp.h"

int register_table(const struct ParseTable *pt)
{
    (void)pt;
    return -1;
}

struct TableInfo *find_table(const char *name)
{
    (void)name;
    return NULL;
}

int col_index(const char *table, const char *col)
{
    (void)table;
    (void)col;
    return -1;
}
