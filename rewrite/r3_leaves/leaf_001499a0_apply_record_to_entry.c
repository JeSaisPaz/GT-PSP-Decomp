/* GT PSP EBOOT 0x001499A0 - copy a settings record into the race-record body at +0x14AC. */
#include "r3_leaves.h"

void leaf_001499a0_apply_record_to_entry(const R3LeafArray4 *self, u32 index, const u8 *record)
{
    u8 *target = r3_fn_00148f78(self, index);
    r3_fn_0014b1c8(target, record, 1u);
}
