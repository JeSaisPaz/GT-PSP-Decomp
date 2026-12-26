/* GT PSP EBOOT 0x001a9750 - release range. */
#include "c2r3_hb210.h"
void r3h210_001a9750_release_range(R3Hb210RangeOwner *self)
{
    R3Hb210Slot temp;
    u8 scratch[4];
    u8 *first = GT_LOAD_P(u8, self->begin_12c);
    u8 *middle = GT_LOAD_P(u8, self->middle_130);
    u8 *last = GT_LOAD_P(u8, self->end_134);

    GT_STORE_P(self->begin_12c , 0);
    GT_STORE_P(self->middle_130 , 0);
    GT_STORE_P(self->end_134 , 0);
    r3_hb210_walk_003f519c(first, middle, scratch);
    if (first != 0) {
        s32 diff = (s32)(last - first);
        u32 bytes = (u32)((diff >> 2) << 2);
        r3_hb210_free_00257c54(first, bytes, 4u);
    }
    r3_hb210_make_tag_001af95c(&temp, &r3_hb210_empty_tag_004f2ed8);
    if (&self->slot_0b8 != &temp)
        r3_hb210_assign_slot_00257ad8(&self->slot_0b8, GT_LOAD_P(R3Hb210Ref, temp.value_00));
    (void)r3_hb210_release_002579ec(&temp);
}
