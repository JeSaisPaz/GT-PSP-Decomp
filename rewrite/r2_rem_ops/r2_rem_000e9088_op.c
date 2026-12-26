/* GT PSP EBOOT 0x000e9088 - submit packed record through callback slot */
#include "r2_rem_ops.h"

void *r2_rem_000e9088_op(GenSelf_000e9088 *self, u32 value2_word, u32 value3, u32 value4,
                        u32 value5_word, u32 value6_word)
{
  u16 value2 = (u16) value2_word;
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  GenStack_000e9088 local;
  GenObj_000e9088 *object = GT_LOAD_P(GenObj_000e9088, self->f_538);

  local.f_0 = value3;
  local.f_4 = value4;
  local.f_8 = value2;
  local.f_a = value5;
  local.f_b = value6;
  return GT_LOAD_FN(GenVfn_000e9088_1, GT_LOAD_P(GenVt_000e9088, object->f_0)->f_f4)(object, 0, 0xffffffffu, 5, &local, 0x10);
}
