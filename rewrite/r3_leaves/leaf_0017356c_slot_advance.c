/* GT PSP EBOOT 0x0017356c - advance the slot halfword at +0x156 within start..start+span. */
#include "r3_leaves.h"

u32 leaf_0017356c_slot_advance(R3UpdateContext *self, u32 index)
{
    u32 count = self->counters_156[index];
    u32 next = (count + 1u) & 0xFFFFu;
    u32 result = 0u;
    if (count != 0u) {
        s32 span = self->span_176;
        s32 start = self->start_174;
        self->counters_156[index] = (u16)next;
        result = (count == (u32)start) ? 1u : 0u;
        if (!((s32)next < start + span))
            self->counters_156[index] = (u16)start;
    }
    return result;
}
