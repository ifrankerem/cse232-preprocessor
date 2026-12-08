#include "T_header.h"

int main()
{
@int T1(10,6): no, c1, c2 c3, tot, av
@read T1 < tests/file1
@init T1(tot) = 0
@colsum T1(av)
@arith T1 tot = c2 * c1 + c3 / 2
@arith T1(av) = c1 + c2 - c3
@colaver T1(c2)
@print T1
return 0;
}
