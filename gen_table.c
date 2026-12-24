#include "pp.h"

void gen_int(FILE *out, const struct ParseTable *pt)
{
    const char *t = pt->tablename;

    fprintf(out, "char %s_col[%d][%d] = {", t, pt->ncolnames, NAME_LEN);
    for (int i = 0; i < pt->ncolnames; i++)
    {
        if (i > 0)
            fprintf(out, ", ");
        fprintf(out, "\"%s\"", pt->colnames[i]);
    }
    fprintf(out, "};\n");
    fprintf(out, "in t %s_nrows = %d, %s_ncols = %d;\n", t, pt->nrows, t, pt->ncols);
    fprintf(out, "int %s[%d][%d];\n", t, pt->nrows, pt->ncols);
}

void gen_read(FILE *out, const struct ParseTable *pt)
{
    const char *t = pt->tablename;

    fprintf(out, "{\n");
    fprintf(out, "    FILE *fp = fopen(\"%s\", \"r\");\n", pt->filename);
    fprintf(out, "    if (fp == NULL) {\n");
    fprintf(out, "        printf(\"Cannot open %s\\n\");\n", pt->filename);
    fprintf(out, "        return 1;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++)\n", t);
    fprintf(out, "        for (int j = 0; j < %s_ncols; j++)\n", t);
    fprintf(out, "            fscanf(fp, \"%%d\", &%s[i][j]);\n", t);
    fprintf(out, "    fclose(fp);\n");
    fprintf(out, "}\n");
}

void gen_print(FILE *out, const struct ParseTable *pt)
{
    const char *t = pt->tablename;

    fprintf(out, "{\n");
    fprintf(out, "    for (int i = 0; i < %s_ncols; i++)\n", t);
    fprintf(out, "        printf(\"%%s\\t\", %s_col[i]);\n", t);
    fprintf(out, "    printf(\"\\n\");\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++) {\n", t);
    fprintf(out, "        for (int j = 0; j < %s_ncols; j++)\n", t);
    fprintf(out, "            printf(\"%%d\\t\", %s[i][j]);\n", t);
    fprintf(out, "        printf(\"\\n\");\n");
    fprintf(out, "    }\n");
    fprintf(out, "}\n");
}

void gen_init(FILE *out, const struct ParseTable *pt)
{
    int col = col_index(pt->tablename, pt->colnames[0]);

    fprintf(out, "{\n");
    fprintf(out, "    for (int i = 0; i < %s_nrows; i++)\n", pt->tablename);
    fprintf(out, "        %s[i][%d] = %s;\n", pt->tablename, col, pt->value);
    fprintf(out, "}\n");
}