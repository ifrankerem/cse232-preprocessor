#include <stdio.h>
#include <string.h>
#include "pp.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s file.c\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1],"r");
    FILE *f2 = fopen("expanded.c", "w");
    if(!f || !f2)
    {
        fprintf(stderr,"Can't open files!\n");
        return 1;
    }
    int line_count = 1;
    char buf[256];
    struct ParseTable pt;
    while((fgets(buf,sizeof(buf),f)) != NULL)
    {
        int i = 0;
        while(buf[i] == ' ' || buf[i] == '\t')
            i++;
        if(buf[i] != '@')
            fwrite(buf,sizeof(char),strlen(buf),f2);
        else
        {
            if(parse_line(buf, &pt) == -1)
                return(fprintf(stderr,"line %d: invalid line\n",line_count),1);

            if(strcmp(pt.directive,"int") != 0)
            {
                if(find_table(pt.tablename) == NULL)
                    return(fprintf(stderr,"line %d: invalid table!\n",line_count),1);

                for(int i = 0; i < pt.ncolnames; i++)
                {
                    if(!(pt.colnames[i][0] <= '9' && pt.colnames[i][0] >= '0'))
                    {
                        if(col_index(pt.tablename, pt.colnames[i]) == -1)
                            return(fprintf(stderr,"line %d: invalid column name!\n",line_count),1);
                    }
                }
                if(strcmp(pt.directive,"read") == 0)
                    gen_read(f2, &pt);
                else if(strcmp(pt.directive,"print") == 0)
                    gen_print(f2, &pt);
                else if(strcmp(pt.directive,"init") == 0)
                    gen_init(f2, &pt);
                else if(strcmp(pt.directive,"arith") == 0)
                    gen_arith(f2, &pt);
                else if(strcmp(pt.directive,"colsum") == 0)
                    gen_colsum(f2, &pt);
                else if(strcmp(pt.directive,"colaver") == 0)
                    gen_colaver(f2, &pt);
            }
            else
            {
                if(register_table(&pt) == -1)
                    return(fprintf(stderr,"line %d: reached max table capacity or there is already this table!\n",line_count),1);
                gen_int(f2,&pt);
            }
        }
        line_count++;
    }


    fclose(f);
    fclose(f2);
    return 0;
}
