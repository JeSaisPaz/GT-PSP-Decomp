/* GT PSP EBOOT 0x00161C40 - store clamped non-negative x at object+0x78 if changed, set flags. */
#include "r3_batch.h"

void batch_00161c40_store_float_78_if_changed(float x, R3BatchFlagObj *object)
{
    if (x < 0.0f)
        x = 0.0f;
    if (x != object->f_78) {
        object->f_78 = x;
        object->flags_e4 = object->flags_e4 | 4u;
        object->flags_e0 = object->flags_e0 | 0x00100000u;
    }
}
