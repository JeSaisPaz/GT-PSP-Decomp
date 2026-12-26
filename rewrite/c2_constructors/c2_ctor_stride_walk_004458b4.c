/* GT PSP EBOOT 0x004458b4 - walk from begin to end in 112-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_004458b4(C2Stride_0070 *begin, C2Stride_0070 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 112;
    } while (more);
}
