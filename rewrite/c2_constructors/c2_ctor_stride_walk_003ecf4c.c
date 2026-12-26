/* GT PSP EBOOT 0x003ecf4c - walk from begin to end in 36-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_003ecf4c(C2Stride_0024 *begin, C2Stride_0024 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 36;
    } while (more);
}
