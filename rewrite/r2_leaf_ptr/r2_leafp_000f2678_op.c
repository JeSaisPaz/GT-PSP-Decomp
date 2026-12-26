/* GT PSP EBOOT 0x000f2678 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_000f2678_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third, R2LeafPObjB *fourth)
{
  float amount;
  amount = ((r2_bits_f32((u32) third->u32_0) * r2_bits_f32((u32) self->u32_0)) + (r2_bits_f32((u32) third->u32_4) * r2_bits_f32((u32) self->u32_4))) + (r2_bits_f32((u32) third->u32_8) * r2_bits_f32((u32) self->u32_8));
  if (amount != 0.0f)
  {
    fourth->u32_0 = r2_f32_bits(gt_fpu_div((float) (-((((r2_bits_f32((u32) self->u32_0) * r2_bits_f32((u32) other->u32_0)) + (r2_bits_f32((u32) self->u32_4) * r2_bits_f32((u32) other->u32_4))) + (r2_bits_f32((u32) self->u32_8) * r2_bits_f32((u32) other->u32_8))) + r2_bits_f32((u32) self->u32_c))), amount));
  }
  return amount != 0.0f;
}

