/* GT PSP EBOOT 0x001405D8 - whether the selection kind is allowed by the car state; returns the answer in v0/v1. */
#include "r3_batch.h"

u64 leaf_001405d8_can_select_kind(R3CarHolder *self, s32 kind)
{
    const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    u32 answer;
    u32 mask;

    if (kind <= 0) {
        answer = 6u;
    } else if (!(kind < 7)) {
        answer = 0xFFFFFFFFu;
    } else if (car->mode_03 == 2 || car->byte_0E != 0u) {
        answer = 0u;
    } else if ((mask = kind >= 6 ? 0x10u : (1u << (kind - 1)), (car->byte_0B & mask) != 0u)) {
        answer = 0u;
    } else if (kind == 3) {
        answer = r3_fn_00140588(self) != 0u ? 1u : 0u;
    } else if (kind != 2) {
        answer = 1u;
    } else {
        answer = car->preset_slots_540[1] != 0u ? 1u : 0u;
    }
    return ((u64)answer << 32) | (u64)answer;
}
