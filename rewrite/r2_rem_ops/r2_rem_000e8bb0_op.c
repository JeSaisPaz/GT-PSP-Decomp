/* GT PSP EBOOT 0x000e8bb0 - submit timestamp and two u16 values through callback */
#include "r2_rem_ops.h"

void *r2_rem_000e8bb0_op(GenSelf_000e8bb0 *self, u32 value2_word, u32 value3_word, u32 value4_word, s32 value5, u32 value6, float fvalue7)
{
  u16 value2 = (u16) value2_word;
  u16 value3 = (u16) value3_word;
  u8 value4 = (u8) value4_word;
  GenStack_000e8bb0 local;
  GenObj_000e8bb0 *object;
  u64 base = GT_LOAD_FN(GenVfn_000e8bb0_1, GT_LOAD_P(GenVt_000e8bb0, self->f_0)->f_18)(self, 0, gt_ptr_from_u32(value3_word), gt_ptr_from_u32(value4_word), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  s32 delta = (s32)((u32)value5 * 1000u);
  u64 total = base + (u64)(s64)delta;

  local.f_0 = (u32)total;
  local.f_4 = (u32)(total >> 32);
  local.f_8 = value3;
  local.f_a = value2;
  local.f_c = value4;
  object = GT_LOAD_P(GenObj_000e8bb0, self->f_538);
  return GT_LOAD_FN(GenVfn2_000e8bb0_1, GT_LOAD_P(GenVt2_000e8bb0, object->f_0)->f_f4)(object, 0, 0xffffffffu, 8, &local, 0x10);
}
