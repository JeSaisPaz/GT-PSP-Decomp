/* GT PSP EBOOT 0x003606a8 - clamp a signed span to a limit */
#include "r7_cxxrt.h"

u32 cxxrt_span_limit_003606a8(u32 unused_first, u32 unused_second, s32 start, s32 end, u32 limit)
{
    u32 span;

    (void)unused_first;
    (void)unused_second;
    span = (u32)(end - start);
    return span < limit ? span : limit;
}
