/* GT PSP EBOOT 0x00443024 - walk from begin to end in 84-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00443024(C2Stride_0054 *begin, C2Stride_0054 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 84;
    } while (more);
}
