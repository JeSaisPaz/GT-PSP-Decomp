/* GT PSP EBOOT 0x00153AD4 - progress of x between spec+0x1410 and +0x1414. */
#include "r3_batch.h"

float batch_00153ad4_record_progress(float x, R3SpecHolderC *self)
{
  const R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  float low = spec->value_1410;
  float result = 0.0f;
  if (!(x <= low))
  {
    float high = spec->value_1414;
    result = 1.0f;
    if (!(high <= x))
      result = gt_fpu_div(gt_fpu_sub(x, low), gt_fpu_sub(high, low));
  }
  return result;
}

