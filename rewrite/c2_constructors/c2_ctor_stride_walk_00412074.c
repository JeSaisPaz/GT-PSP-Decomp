/* GT PSP EBOOT 0x00412074 - walk from begin to end in 16-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00412074(C2Stride_0010 *begin, C2Stride_0010 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 16;
    } while (more);
}
