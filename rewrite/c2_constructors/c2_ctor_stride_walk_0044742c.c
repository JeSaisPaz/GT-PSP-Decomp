/* GT PSP EBOOT 0x0044742c - walk from begin to end in 24-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_0044742c(C2Stride_0018 *begin, C2Stride_0018 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 24;
    } while (more);
}
