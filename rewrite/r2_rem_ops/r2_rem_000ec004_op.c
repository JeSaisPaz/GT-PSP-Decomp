/* GT PSP EBOOT 0x000ec004 - bounds-checked byte write plus flag refresh */
#include "r2_rem_ops.h"

void r2_rem_000ec004_op(GenSelf_000ec004 *self, s32 index, u32 value_word)
{
  u8 value = (u8) value_word;
  if (index < 0 || self->f_d8 <= index)
    return;
  GT_LOAD_P(u8, self->f_d4)[index] = value;
  r2_ext_000ebc00(self, index);
  return;
}
