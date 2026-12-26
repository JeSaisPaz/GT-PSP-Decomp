/* GT PSP EBOOT 0x0015536C - initialize a subrecord's 0x9C word if unset. */
#include "r3_rows.h"

void leaf_0015536c_set_record_value(R3LeafArray4 *self, u32 index)
{
    R3RaceSubRecord *record = r3_fn_00155180(self, index);

    if (record->word_9C == 0xFFFFFFFFu)
        record->word_9C = r3_fn_00154d40(self);
}
