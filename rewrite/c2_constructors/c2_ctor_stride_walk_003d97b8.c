/* GT PSP EBOOT 0x003d97b8 - walk from begin to end in 2-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_003d97b8(C2Stride_0002 *begin, C2Stride_0002 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 2;
    } while (more);
}
