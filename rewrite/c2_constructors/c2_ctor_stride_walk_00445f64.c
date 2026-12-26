/* GT PSP EBOOT 0x00445f64 - walk from begin to end in 240-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00445f64(C2Stride_00f0 *begin, C2Stride_00f0 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 240;
    } while (more);
}
