/* GT PSP EBOOT 0x0010a370 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
R2LeafPObjB * r2_leafp_0010a370_param(float value, R2LeafPObjB *self, R2LeafPObjB *other)
{
  self->u32_0 = r2_f32_bits(gt_fpu_mul((float) r2_bits_f32((u32) other->u32_0), value));
  self->u32_4 = r2_f32_bits(gt_fpu_mul((float) value, r2_bits_f32((u32) other->u32_4)));
  self->u32_8 = r2_f32_bits(gt_fpu_mul((float) value, r2_bits_f32((u32) other->u32_8)));
  self->u32_c = r2_f32_bits((float) r2_bits_f32((u32) other->u32_c));
  return self;
}

