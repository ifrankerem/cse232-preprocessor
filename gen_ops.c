#include "pp.h"

void gen_arith(FILE *out, const struct ParseTable *pt)
{
    int target = col_index(pt->tablename, pt->colnames[0]);

    fprintf(out, "{\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++)\n", pt->tablename);
    fprintf(out, "        %s[i][%d] = ", pt->tablename, target);

    for (int j = 1; j < pt->ncolnames; j++)
    {
        if (j > 1)
            fprintf(out, " %c ", pt->oper[j - 2]);

        int col = col_index(pt->tablename, pt->colnames[j]);

        if (col == -1)
            fprintf(out, "%s", pt->colnames[j]);
        else
            fprintf(out, "%s[i][%d]", pt->tablename, col);
    }

    fprintf(out, ";\n");
    fprintf(out, "}\n");
}

void gen_colsum(FILE *out, const struct ParseTable *pt)
{
    int col = col_index(pt->tablename, pt->colnames[0]);

    fprintf(out, "{\n");
    fprintf(out, "    TBLresult = 0;\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++)\n", pt->tablename);
    fprintf(out, "        TBLresult += %s[i][%d];\n", pt->tablename, col);
    fprintf(out, "    printf(\"Sum of column %s: %%d\\n\", TBLresult);\n", pt->colnames[0]);
    fprintf(out, "}\n");
}

void gen_colaver(FILE *out, const struct ParseTable *pt)
{
    int col = col_index(pt->tablename, pt->colnames[0]);

    fprintf(out, "{\n");
    fprintf(out, "    TBLresult = 0;\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++)\n", pt->tablename);
    fprintf(out, "        TBLresult += %s[i][%d];\n", pt->tablename, col);
    fprintf(out, "    printf(\"Average of column %s: %%.2f\\n\", (double)TBLresult / %s_nrows);\n", pt->colnames[0], pt->tablename);
    fprintf(out, "}\n");
}