/* GT PSP EBOOT 0x0015cfd4 - row[pair/2].float at +0x36C minus the f13 float value. */
#include "r3_leaves.h"

float leaf_0015cfd4_row_float_minus_value(float unused_first, float value, R3CarSpec *self, s32 index)
{
  (void) unused_first;
  return gt_fpu_sub(self->rows_36C[index >> 1].value_00, value);
}

