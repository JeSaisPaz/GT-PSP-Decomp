/* GT PSP EBOOT 0x00006a54 - store a watched target and query its handle count. */
#include "r1_render.h"

extern u32 render_watch_count_0005ae58(u32 target);

void mspectatordisplayfac_callee(GtRenderWatch *slot, u32 target)
{
    u32 count = 0u;

    slot->target = target;
    if (target != 0u)
        count = render_watch_count_0005ae58(target);
    slot->count = count;
    slot->flag = 0u;
}
