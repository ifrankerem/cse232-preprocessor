#include <stdio.h>
#include "pp.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file.c\n", argv[0]);
        return 1;
    }
    return 0;
}
