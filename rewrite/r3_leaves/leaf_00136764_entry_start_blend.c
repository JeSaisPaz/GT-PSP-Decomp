/* GT PSP EBOOT 0x00136764 - start blend from the selected entry's kind and D4+1.5, clamped to 0..1. */
#include "r3_leaves.h"

float leaf_00136764_entry_start_blend(const R3CarHolder *self, u32 index)
{
    R3WheelState *entry = r3_fn_00151300(self, index);
    u8 kind = entry->kind_E9;
    float t, u;
    if (kind == 1u || kind == 10u || kind == 11u)
        return 0.0f;
    t = gt_fpu_neg(gt_fpu_add(entry->compression_velocity_D4, 1.5f));
    if (t < 0.0f)
        return 0.0f;
    u = gt_fpu_add(t, 0.5f);
    if (u > 1.0f)
        return 1.0f;
    return u;
}
