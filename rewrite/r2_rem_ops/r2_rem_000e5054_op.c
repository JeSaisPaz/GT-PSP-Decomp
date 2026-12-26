/* GT PSP EBOOT 0x000e5054 - sample four floats and refresh motion state */
#include "r2_rem_ops.h"

void r2_rem_000e5054_op(float value, GenSelf_000e5054 *self, u32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenObj_000e5054 *object = GT_LOAD_P(GenObj_000e5054, self->f_c);
  float *source = GT_LOAD_FN(GenVfn_000e5054_1, GT_LOAD_P(GenVt_000e5054, object->f_0)->f_38)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4_word), value);
  float local[4];

  local[0] = source[0];
  local[1] = source[1];
  local[2] = source[2];
  local[3] = source[3];
  gen_callee_000cdbd0(value, self->f_30, local, value2, value3, value4);
  return;
}
