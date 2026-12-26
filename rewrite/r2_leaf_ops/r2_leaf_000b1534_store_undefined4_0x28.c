/* GT PSP EBOOT 0x000b1534 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000b1534_store_undefined4_0x28(R2LeafOpObjA *self, R2LeafOpObjA *other)
{
  self->u32_28 = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_10;
  self->u32_2c = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_18;
  self->u32_30 = r2_f32_bits((float) (-r2_bits_f32((u32) GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->s32_14)));
  self->float_34 = -r2_bits_f32((u32) GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_28);
  self->u32_38 = r2_f32_bits((float) (-r2_bits_f32((u32) GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_30)));
  self->u32_3c = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_2c;
  self->u32_40 = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_1c;
  self->u32_44 = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_24;
  self->float_48 = gt_fpu_neg(GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->float_20);
  self->u32_64 = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_6cc;
  self->u32_68 = GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->u32_6d4;
  self->float_6c = gt_fpu_neg(GT_LOAD_P(R2LeafOpObjA, other->ptr_4)->float_6d0);
  return;
}

