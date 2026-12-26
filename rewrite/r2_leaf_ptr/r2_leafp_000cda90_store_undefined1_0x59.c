/* GT PSP EBOOT 0x000cda90 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000cda90_store_undefined1_0x59(R2LeafPObjE *self)
{
    u32 value;
    self->u32_50 = 0x3f800000;
    value = 0;
    self->u8_59 = 1;
    self->u32_0 = 0;
    self->u32_4 = 0;
    self->u32_8 = 1;
    self->u32_c = 0;
    self->u32_28 = 0;
    self->u32_10 = 0;
    self->u32_14 = 0;
    self->u32_18 = 0;
    self->u32_1c = 0;
    self->u32_20 = 0;
    self->u8_24 = 0;
    self->u8_25 = 0;
    self->u8_26 = 0;
    self->u8_27 = 0;
    self->u32_2c = 0;
    self->u32_30 = 0;
    self->u8_34 = 0;
    self->u32_38 = 0;
    self->u8_3c = 0;
    self->u32_40 = 0;
    self->u32_44 = 0;
    self->u8_48 = 0;
    self->u32_4c = 0;
    self->u32_54 = 0;
    self->u8_58 = 1;
    self->u8_5a = 0;
    self->u8_5b = 0;
    self->u32_5c = 0;
    self->u32_60 = 0;
    self->u32_64 = 0;
    self->u32_68 = 0;
    self->u32_6c = 0;
    self->u32_70 = 0;
    self->u32_74 = 0;
    self->u32_78 = 0x481907ff;
    for (value = 0; value != 0x10; value++) {
        self->arr_c0[value] = 0x481907ff;
        self->arr_100[value] = 0;
    }
    self->u32_140 = 0;
    self->u32_194 = 0;
    value = 0;
    self->u8_198 = 0;
    self->u8_199 = 0;
    self->u32_19c = 0;
    self->u32_1a8 = 0;
    self->u32_1a0 = 0;
    self->u32_1a4 = 0;
    self->u32_1ac = 0;
    self->u32_1b8 = 0;
    self->u32_1b0 = 0;
    self->u32_1b4 = 0;
    self->u32_1bc = 0;
    self->u32_1c8 = 0;
    self->u32_1c0 = 0;
    self->u32_1c4 = 0;
    for (value = 0; value != 4; value++) {
        self->arr_184[value] = 0x481907ff;
    }
    return;
}
