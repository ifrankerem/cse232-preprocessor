#include "T_header.h"

int main()
{
@int W(3,20): c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, c12, c13, c14, c15, c16, c17, c18, c19, c20
@read W < tests/wide
@arith W(c20) = c1 + c2 * 2 - c3 / 3 + c19
@colsum W(c20)
@colaver W(c1)
@print W
return 0;
}
