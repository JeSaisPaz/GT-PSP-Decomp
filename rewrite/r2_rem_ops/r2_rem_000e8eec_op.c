/* GT PSP EBOOT 0x000e8eec - pack typed event and submit through callback slot */
#include "r2_rem_ops.h"

void *r2_rem_000e8eec_op(GenSelf_000e8eec *self, u32 value_word, u8 *source, u32 flag_word)
{
  u8 value = (u8) value_word;
  u8 flag = (u8) flag_word;
  GenStack_000e8eec local;
  GenObj_000e8eec *object = GT_LOAD_P(GenObj_000e8eec, self->f_538);

  local.f_0 = value;
  local.f_1 = source[0];
  local.f_2 = flag;
  local.f_3 = 1;
  return GT_LOAD_FN(GenVfn_000e8eec_1, GT_LOAD_P(GenVt_000e8eec, object->f_0)->f_f4)(object, 2, source[2], 9, &local, 0xf4);
}
