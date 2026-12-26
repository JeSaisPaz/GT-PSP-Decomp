/* GT PSP EBOOT 0x0041bc40 - walk from begin to end in 12-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_0041bc40(C2Stride_000c *begin, C2Stride_000c *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 12;
    } while (more);
}
