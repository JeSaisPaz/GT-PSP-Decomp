/* GT PSP EBOOT 0x001369cc - suspension spring/damper terms from three setup bytes. */
#include "r3_leaves.h"

void leaf_001369cc_suspension_terms(R3EnvState *self, const R3EnvSettings *setup)
{
  const float hundredth = r3_bits_f32(0x3C23D70Au);
  const float fifty = r3_bits_f32(0x42480001u);
  float b;
  float rest;
  self->spring_78 = r3_mul(gt_fpu_cvt_s_w((s32) setup->spring_20), hundredth);
  b = r3_mul(gt_fpu_cvt_s_w((s32) setup->damper_21), r3_bits_f32(0x3E8E38E4u));
  self->damper_7C = gt_fpu_div(b, fifty);
  rest = gt_fpu_sub(r3_bits_f32(0x41DE38E4u), b);
  self->rest_80 = gt_fpu_div(r3_mul(r3_mul(gt_fpu_cvt_s_w((s32) setup->rest_22), hundredth), fifty), rest);
}

