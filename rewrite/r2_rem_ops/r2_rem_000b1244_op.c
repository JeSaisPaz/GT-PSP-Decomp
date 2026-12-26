/* GT PSP EBOOT 0x000b1244 - validate bound pointers and query float value */
#include "r2_rem_ops.h"

float r2_rem_000b1244_op(GenSelf_000b11ac *self, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  GenObj_000b11ac *object;

  if (self->f_4 == 0 || self->f_8 == 0 || self->f_c == 0 || self->f_10 == 0 ||
      self->f_18 == 0 || self->f_1c == 0 || self->f_20 == 0 || self->f_28 == 0 ||
      self->f_2c == 0 || self->f_30 == 0)
    return 0.0f;
  object = GT_LOAD_P(GenObj_000b11ac, self->f_38);
  return GT_LOAD_FN(GenVfn_000b11ac_1, GT_LOAD_P(GenVt_000b11ac, object->f_0)->f_28)(object, &self->f_4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
