/* GT PSP EBOOT 0x003ed070 - walk from begin to end in 8-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_003ed070(C2Stride_0008 *begin, C2Stride_0008 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 8;
    } while (more);
}
