/* GT PSP EBOOT 0x00154DF8 - reset and forward a race packet through the callback. */
#include "r3_rows.h"

void leaf_00154df8_dispatch_reset(R3LeafArray4 *self, u32 index)
{
    u32 payload[16];
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    R3CarHolder *slot = r3_slot_00148ff8(self, index);

    if (GT_LOAD_P(R3RaceCallback, self->callback_1C) != 0) {
        R3RaceCallback *callback;
        u32 value;

        r3_fn_001553b8(sub);
        r3_fn_00155b58(slot);
        value = r3_fn_00154d40(self);
        r3_fn_001560d8(slot, payload, value);
        callback = GT_LOAD_P(R3RaceCallback, self->callback_1C);
        GT_LOAD_FN(R3RaceNotifyFn, GT_LOAD_P(const R3RaceCallbackVtable, callback->vtbl_00)->notify_08)(callback, index, (u8 *)payload);
    }
}
