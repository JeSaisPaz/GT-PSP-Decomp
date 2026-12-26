/* GT PSP EBOOT 0x00128a0c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00128a0c_store_undefined1_0x155(R2LeafOpObjY *self, R2LeafOpObjAF *other, R2LeafOpObjAE *third)
{
    u8 flag;
    flag = self->u8_155;
    other->u8_182 = 6;
    other->u8_28 = flag;
    other->u8_19c = third->u8_d;
    other->u8_19d = third->u8_e;
    other->u8_19e = third->u8_f;
    other->u8_19f = third->u8_10;
    other->u8_1a0 = third->u8_11;
    other->u8_1a1 = third->u8_12;
    other->u8_1a2 = third->u8_13;
    other->u8_1a3 = third->u8_14;
    other->u8_1a4 = third->u8_15;
    other->u8_1a5 = third->u8_16;
    other->u8_1a6 = third->u8_17;
    flag = third->u8_18;
    other->u8_180 = 6;
    other->u8_1a7 = flag;
    other->u8_184 = third->u8_1;
    other->u8_185 = third->u8_2;
    other->u8_186 = third->u8_3;
    other->u8_187 = third->u8_4;
    other->u8_188 = third->u8_5;
    other->u8_189 = third->u8_6;
    other->u8_18a = third->u8_7;
    other->u8_18b = third->u8_8;
    other->u8_18c = third->u8_9;
    other->u8_18d = third->u8_a;
    other->u8_18e = third->u8_b;
    flag = third->u8_c;
    other->u8_181 = 6;
    other->u8_18f = flag;
    other->u8_190 = third->u8_19;
    other->u8_191 = third->u8_1a;
    other->u8_192 = third->u8_1b;
    other->u8_193 = third->u8_1c;
    other->u8_194 = third->u8_1d;
    other->u8_195 = third->u8_1e;
    other->u8_196 = third->u8_1f;
    other->u8_197 = third->u8_20;
    other->u8_198 = third->u8_21;
    other->u8_199 = third->u8_22;
    other->u8_19a = third->u8_23;
    other->u8_19b = third->u8_24;
    return;
}
