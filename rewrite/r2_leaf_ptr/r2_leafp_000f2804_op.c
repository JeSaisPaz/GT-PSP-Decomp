/* GT PSP EBOOT 0x000f2804 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000f2804_op(float value, R2LeafPObjB *self, R2LeafPObjB *other)
{
  self->u32_0 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_0), gt_fpu_mul(r2_bits_f32((u32) other->u32_0), value)));
  self->u32_4 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_4), gt_fpu_mul(value, r2_bits_f32((u32) other->u32_4))));
  self->u32_8 = r2_f32_bits(gt_fpu_add((float) r2_bits_f32((u32) self->u32_8), gt_fpu_mul(value, r2_bits_f32((u32) other->u32_8))));
  return;
}

