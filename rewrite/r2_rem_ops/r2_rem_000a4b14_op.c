/* GT PSP EBOOT 0x000a4b14 - initialise blended object handle */
#include "r2_rem_ops.h"
void r2_rem_000a4b14_op(float weight, R2RemBlendObject *self, u8 *first, u8 *second)
{
    u8 *selected = first;
    if (first == 0) {
        selected = second;
    }
    if (second == 0) {
        second = first;
    }
    GT_STORE_P(self->vtable_0 , r2_data_004bec68);
    GT_STORE_P(self->linked_4 , selected);
    GT_STORE_P(self->object_8 , second);
    self->weight_c = 1.0f - weight;
    self->weight_10 = weight;
    GT_STORE_P(self->vtable_14 , r2_data_004c0110);
    if (second == 0) {
        GT_STORE_P(self->container_18 , 0);
    } else {
        GT_STORE_P(self->container_18 , second + 0xac);
    }
    return;
}
