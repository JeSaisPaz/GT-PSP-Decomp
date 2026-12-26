/* GT PSP EBOOT 0x0013891C - steering term from the selected half-index row and two spec values. */
#include "r3_batch.h"

float leaf_0013891c_steering_term(const R3CarHolder *self, u32 selector)
{
  const u32 index = (u32) (((s32) selector) >> 1);
  const R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  const float first = r3b_neg(spec->rows_36C[index].value_04);
  const float second = gt_fpu_sub(spec->values_318[index], spec->values_330[index]);
  return gt_fpu_add(gt_fpu_sub(first, second), spec->rows_36C[index].value_00);
}

