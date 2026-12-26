/* GT PSP EBOOT 0x000e6bc8 - attempt virtual lookup and store result code */
#include "r2_rem_ops.h"

u32 r2_rem_000e6bc8_op(GenSelf_000e6bc8 *self, u32 value_word, u32 value3)
{
  u8 value = (u8) value_word;
  GenObj_000e6bc8 *object = GT_LOAD_P(GenObj_000e6bc8, self->f_538);
  u32 flag = value & 0xffu;

  if (GT_LOAD_FN(GenVfn_000e6bc8_2, GT_LOAD_P(GenVt_000e6bc8, object->f_0)->f_a0)(object, gt_ptr_from_u32(value_word), gt_ptr_from_u32(value3)) == 0)
  {
    object = GT_LOAD_P(GenObj_000e6bc8, self->f_538);
    if (GT_LOAD_FN(GenVfn_000e6bc8_1, GT_LOAD_P(GenVt_000e6bc8, object->f_0)->f_38)(object, self->f_a8, flag) == 0)
      return 0;
  }
  self->f_560 = 0;
  return 2;
}
