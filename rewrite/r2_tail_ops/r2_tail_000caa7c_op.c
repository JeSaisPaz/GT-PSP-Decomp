/* GT PSP EBOOT 0x000caa7c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000caa7c_op(R2TailObjI *self, R2TailObjJ *other)
{
  self->float_14 = gt_fpu_mul((float) other->u8_0, 0.017453292f);
  self->u32_18 = r2_f32_bits(gt_fpu_mul((float) ((float) other->u8_1), 0.01f));
  self->float_1c = gt_fpu_mul((float) other->u8_2, 0.017453292f);
  self->float_20 = gt_fpu_mul((float) other->u8_3, 0.017453292f);
  self->float_24 = gt_fpu_mul((float) other->u8_4, 0.017453292f);
  self->float_28 = gt_fpu_mul((float) other->u8_5, 0.017453292f);
  self->float_2c = gt_fpu_mul((float) other->u8_6, 0.017453292f);
  self->float_30 = gt_fpu_mul((float) other->u8_7, 0.017453292f);
  self->u8_34 = other->u8_8 != 0;
  self->float_38 = gt_fpu_mul((float) other->u8_9, 0.2777778f);
  self->float_3c = gt_fpu_mul((float) other->u8_a, 0.01f);
  self->float_40 = gt_fpu_mul((float) other->u8_b, 0.2777778f);
  self->u8_44 = other->u8_c;
  self->u8_45 = other->u8_d;
  self->u8_46 = other->u8_e;
  self->u8_47 = other->u8_f;
  self->u8_48 = other->u8_10;
  self->u8_49 = other->u8_11;
  self->u16_4a = (((u16) other->u8_13) * 0x40) + (((u16) other->u8_13) * (-4));
  self->u16_4c = (((u16) other->u8_15) * 0x40) + (((u16) other->u8_15) * (-4));
  self->u16_4e = (((u16) other->u8_17) * 0x40) + (((u16) other->u8_17) * (-4));
  self->float_50 = gt_fpu_div((float) other->u8_12, 10.0f);
  self->float_54 = gt_fpu_div((float) other->u8_14, 10.0f);
  self->float_58 = gt_fpu_div((float) other->u8_16, 10.0f);
  self->u32_5c = ((u32) other->u8_18) * 100;
  self->u32_60 = ((u32) other->u8_19) * 6;
  self->u32_64 = ((u32) other->u8_1a) * 0x3c;
  self->u32_68 = ((u32) other->u8_1b) * 0x3c;
  self->u32_6c = ((u32) other->u8_1c) * 6;
  self->u32_70 = ((u32) other->u8_1d) * 10;
  self->u32_74 = ((u32) other->u8_1e) * 10;
  self->u32_78 = ((u32) other->u8_1f) * 10;
  self->float_7c = gt_fpu_mul((float) other->u8_20, 0.1f);
  self->float_80 = gt_fpu_mul((float) other->u8_21, 0.01f);
  self->float_84 = gt_fpu_mul((float) other->u8_22, 0.1f);
  self->float_88 = gt_fpu_mul((float) other->u8_23, 0.01f);
  self->float_8c = gt_fpu_mul((float) other->u8_24, 0.1f);
  self->float_90 = gt_fpu_mul((float) other->u8_25, 0.01f);
  return;
}

