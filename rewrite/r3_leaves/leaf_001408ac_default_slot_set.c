/* GT PSP EBOOT 0x001408ac - set slot index (1..6) of owner+0x53F; return 1 when set, else 0. */
#include "r3_leaves.h"

u32 leaf_001408ac_default_slot_set(R3CarHolder *self, s32 index, u32 value)
{
    if (index > 0 && index < 7) {
        GT_LOAD_P(R3CarPhysics, self->car)->preset_slots_540[(s32) ((u32)index - 1u)] = (u8)value;
        return 1u;
    }
    return 0u;
}
