/* GT PSP EBOOT 0x0010d044 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0010d044_store_byte_0x5(R2LeafPObjK *self)
{
  u32 *words;
  float amount;
  u32 value;
  u32 value_b[3];
  if (self->u8_14 < 2)
  {
    amount = r2_bits_f32((u32) self->u32_0);
    self->u32_8 = r2_f32_bits((float) amount);
    self->u32_c = r2_f32_bits((float) amount);
  }
  else
  {
    amount = r2_bits_f32((u32) self->u32_0);
    self->u32_c = r2_f32_bits((float) r2_bits_f32((u32) self->u32_8));
    self->u32_8 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_4), gt_fpu_mul(gt_fpu_sub(amount, r2_bits_f32((u32) self->u32_4)), r2_bits_f32((u32) self->u32_10))));
  }
  value_b[0] = self->u8_14 + 1;
  self->u32_4 = r2_f32_bits((float) amount);
  value = 2;
  words = value_b;
  if (2 < value_b[0])
  {
    words = &value;
  }
  self->u8_14 = (s8) (*words);
  return;
}

