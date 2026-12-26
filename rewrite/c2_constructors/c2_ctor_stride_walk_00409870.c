/* GT PSP EBOOT 0x00409870 - walk from begin to end in 32-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_00409870(C2Stride_0020 *begin, C2Stride_0020 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 32;
    } while (more);
}
