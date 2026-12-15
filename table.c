#include <stddef.h>
#include <string.h>
#include "pp.h"


static struct TableInfo tables[MAX_TABLES];
static int ntables = 0;

int register_table(const struct ParseTable *pt)
{
    if(ntables >= MAX_TABLES)
        return -1;
    if(find_table(pt->tablename) != NULL)
        return -1;
    strcpy(tables[ntables].name,pt->tablename);
    for(int i = 0; i < MAX_COLS; i++)
        strcpy(tables[ntables].cols[i],pt->colnames[i]);
    tables[ntables].nrows = pt->nrows;
    tables[ntables].ncols = pt->ncols;
    ntables++;
    return 0;
}

struct TableInfo *find_table(const char *name)
{
    for(int i = 0; i < ntables ; i++)
    {
        if(strcmp(name, tables[i].name) == 0)
            return &tables[i];
    }
    return NULL;
}

int col_index(const char *table, const char *col)
{
    struct TableInfo *t = find_table(table);
    if(t == NULL)
        return -1;
    for(int i = 0; i < t->ncols; i++)
    {
        if(strcmp(t->cols[i], col) == 0)
            return i;
    }
    return -1;
}
