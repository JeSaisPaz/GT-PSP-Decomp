/* GT PSP EBOOT 0x00161C90 - store clamped non-negative x at object+0x7C if changed, set flags. */
#include "r3_batch.h"

void batch_00161c90_store_float_7c_if_changed(float x, R3BatchFlagObj *object)
{
    if (x < 0.0f)
        x = 0.0f;
    if (x != object->f_7c) {
        object->f_7c = x;
        object->flags_e4 = object->flags_e4 | 4u;
        object->flags_e0 = object->flags_e0 | 0x00100000u;
    }
}
