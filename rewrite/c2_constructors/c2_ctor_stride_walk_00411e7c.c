/* GT PSP EBOOT 0x00411e7c - walk from begin to end in 44-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00411e7c(C2Stride_002c *begin, C2Stride_002c *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 44;
    } while (more);
}
