/* GT PSP EBOOT 0x00154E98 - reset the sub-record and forward the race slot packet. */
#include "r3_rows.h"

void leaf_00154e98_reset_subrecord(R3LeafArray4 *self, u32 index)
{
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    R3CarHolder *packet = r3_slot_00148ff8(self, index);
    u32 value;

    sub->byte_74 = 1u;
    sub->word_3C = 0xFFFFFFFFu;
    sub->word_00 = 0xFFFFFFFFu;
    sub->word_9C = 0xFFFFFFFFu;
    sub->byte_78 = 0u;
    value = r3_fn_00154d40(self);
    r3_fn_001560d8(packet, &sub->word_04, value);
}
