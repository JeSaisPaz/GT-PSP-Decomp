/* GT PSP EBOOT 0x00445f14 - walk from begin to end in 6-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00445f14(C2Stride_0006 *begin, C2Stride_0006 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 6;
    } while (more);
}
