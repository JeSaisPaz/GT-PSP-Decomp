/* GT PSP EBOOT 0x0034d508 - classify a halfword as a run length or guard (1..3) */
#include "r7_stream.h"

u32 stream_classify_halfword_0034d508(u32 unused, const u16 *word)
{
    u16 value;

    (void)unused;
    value = *word;
    if (value == 0x3c00u)
        return 3;
    if (value < 0x3c01u) {
        if (value == 0x3cu)
            return 2;
    } else {
        if (value == 0xfeffu)
            return 2;
        if (value == 0xfffeu)
            return 3;
    }
    return 1;
}
