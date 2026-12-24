#include "T_header.h"

int main()
{
@int A(3,2): x, y
@int B(2,3): x, z, y
@read A < tests/two_a
@read B < tests/two_b
@arith A(x) = x * 2
@arith B y = z - x / 5
@init B(x) = -1
@colsum A(y)
@colsum B(y)
@colaver A(y)
@print A
@print B
return 0;
}
