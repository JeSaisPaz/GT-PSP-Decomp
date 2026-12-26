/* GT PSP EBOOT 0x000e8e38 - build typed event with copied payload */
#include "r2_rem_ops.h"

void *r2_rem_000e8e38_op(GenSelf_000e8e38 *self, u8 *source, u32 value_word, void *data, u32 length)
{
  u8 value = (u8) value_word;
  GenStack_000e8e38 local;
  GenObj_000e8e38 *object = GT_LOAD_P(GenObj_000e8e38, self->f_538);

  local.f_0 = source[0];
  local.f_1 = value;
  local.f_2 = (u8)length;
  local.f_3 = 0;
  gen_callee_00375a88(local.rest, data, length);
  return GT_LOAD_FN(GenVfn_000e8e38_1, GT_LOAD_P(GenVt_000e8e38, object->f_0)->f_f4)(object, 2, source[2], 9, &local, 0xf4);
}
