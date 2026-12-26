/* GT PSP EBOOT 0x00149AD0 - reset the world list, completing the first step and visiting live records. */
#include "r3_leaves.h"

void leaf_00149ad0_reset_list(R3LeafArray4 *self, u32 value)
{
    s32 count;

    if (self->field_20 != 0u)
        r3_fn_00154c18(self, value);
    count = self->count;
    if (count > 0) {
        s32 i = 0;

        do {
            R3RaceCarRecord *record = r3_fn_00148f40(self, (u32)i);
            s32 next = i + 1;

            if (record->word_08 != 0u) {
                void *item = r3_fn_00148ff8(self, (u32)i);
                r3_fn_001527c0(item);
                r3_fn_00142d80(item);
                count = self->count;
            }
            i = next;
        } while (i < count);
    }
}
