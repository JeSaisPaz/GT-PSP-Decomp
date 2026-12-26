/* GT PSP EBOOT 0x00104098 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00104098_store_int_0x68(R2LeafOpObjY *self, s32 value)
{
    self->s32_68 = value + self->s32_68;
    self->s32_70 = value + self->s32_70;
    self->u32_34 = (s32)self->u32_34 + value;
    self->u32_38 = value + (s32)self->u32_38;
    self->s32_3c = value + self->s32_3c;
    self->s32_40 = value + self->s32_40;
    self->s32_44 = value + self->s32_44;
    self->s32_48 = value + self->s32_48;
    self->s32_4c = value + self->s32_4c;
    self->s32_50 = value + self->s32_50;
    self->s32_54 = value + self->s32_54;
    self->s32_58 = value + self->s32_58;
    self->s32_64 = value + self->s32_64;
    self->s32_6c = value + self->s32_6c;
    return;
}
