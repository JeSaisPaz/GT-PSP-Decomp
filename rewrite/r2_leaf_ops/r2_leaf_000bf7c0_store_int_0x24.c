/* GT PSP EBOOT 0x000bf7c0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000bf7c0_store_int_0x24(R2LeafOpObjF *self)
{
    R2LeafOpObjF  *object;
    object = GT_LOAD_P(R2LeafOpObjF, self->ptr_24);
    object->u8_a1 = 0xff;
    object->u32_9c = 0x447a0000;
    object->u32_44 = 0;
    object->u16_48 = 0;
    object->u8_4a = 0;
    object->u8_4b = 0;
    object->u8_50 = 0;
    object->u8_51 = 0xff;
    object->u32_58 = 0x447a0000;
    object->u32_5c = 0x447a0000;
    object->u32_60 = 0x447a0000;
    object->u32_98 = 0x447a0000;
    object->u8_a0 = 0xff;
    return;
}
