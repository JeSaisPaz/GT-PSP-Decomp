/* GT PSP EBOOT 0x0015500C - advance a race packet and forward non-finished slots. */
#include "r3_rows.h"

void leaf_0015500c_dispatch_advance(R3LeafArray4 *self, u32 index)
{
    u32 payload[16];
    R3CarHolder *slot;

    r3_fn_00156050(self, index);
    slot = r3_slot_00148ff8(self, index);
    if (GT_LOAD_P(R3CarPhysics, slot->car)->mode_03 != 4 && GT_LOAD_P(R3RaceCallback, self->callback_1C) != 0) {
        R3RaceCallback *callback;
        u32 value;

        value = r3_fn_00154d40(self);
        r3_fn_001560d8(slot, payload, value);
        callback = GT_LOAD_P(R3RaceCallback, self->callback_1C);
        GT_LOAD_FN(R3RaceNotifyFn, GT_LOAD_P(const R3RaceCallbackVtable, callback->vtbl_00)->notify_08)(callback, index, (u8 *)payload);
    }
}
