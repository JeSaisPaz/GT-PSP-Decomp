/* GT PSP EBOOT 0x000b2758 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000b2758_store_float_0x98(R2LeafPObjB *self, R2LeafPObjB *other)
{
  float amount;
  float amount_b;
  float amount_c;
  amount = r2_bits_f32((u32) other->u32_0);
  amount_c = r2_bits_f32((u32) other->u32_4);
  amount_b = r2_bits_f32((u32) other->u32_8);
  self->float_98 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount, self->float_40), gt_fpu_mul(amount_c, self->float_50)), gt_fpu_mul(amount_b, self->float_60));
  self->float_a0 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount, self->float_48), gt_fpu_mul(amount_c, self->float_58)), gt_fpu_mul(amount_b, self->float_68));
  self->float_9c = gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount, self->float_44), gt_fpu_mul(amount_c, self->float_54)), gt_fpu_mul(amount_b, self->float_64));
  return;
}

