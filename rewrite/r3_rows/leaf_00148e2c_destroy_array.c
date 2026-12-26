/* GT PSP EBOOT 0x00148E2C - destroy the race-record array and release its block. */
#include "r3_rows.h"

void leaf_00148e2c_destroy_array(R3LeafArray4 *self)
{
    R3RaceCarRecord *array = GT_LOAD_P(R3RaceCarRecord, self->array);

    self->count = 0;
    if (array != 0) {
        u32 count;
        R3RaceCarRecord *end;
        R3RaceCarRecord *cursor;

        __builtin_memcpy(&count, (const u8 *)array - 4, sizeof(count));
        end = array + count;
        if (end != array) {
            cursor = end - 1;
            for (;;) {
                const R3RaceRecordVtable *vtbl = GT_LOAD_P(const R3RaceRecordVtable, cursor->vtbl_00);
                R3RaceCarRecord *record = cursor;

                GT_LOAD_FN(GtFn_R3RaceRecordVtable_destroy_00, vtbl->destroy_00)(record);
                if (GT_LOAD_P(R3RaceCarRecord, self->array) == record)
                    break;
                cursor = cursor - 1;
            }
        }
        r3_fn_00360654((void *)((u8 *)array - 8));
        GT_STORE_P(self->array , 0);
    }
}
