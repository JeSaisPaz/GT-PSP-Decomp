/* GT PSP EBOOT 0x004459ec - walk from begin to end in 4-byte steps. */
#include "c2_constructors.h"

void c2_ctor_stride_walk_004459ec(C2Stride_0004 *begin, C2Stride_0004 *end)
{
    u8 *b = (u8 *)begin;
    u8 *e = (u8 *)end;
    int more;
    do {
        more = (b != e);
        b += 4;
    } while (more);
}
