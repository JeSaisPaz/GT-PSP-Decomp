/* GT PSP EBOOT 0x003aa078 - walk from begin to end in 28-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_003aa078(C2Stride_001c *begin, C2Stride_001c *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 28;
    } while (more);
}
