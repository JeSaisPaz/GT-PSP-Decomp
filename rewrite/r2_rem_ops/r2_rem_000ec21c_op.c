/* GT PSP EBOOT 0x000ec21c - read float timing entry by index */
#include "r2_rem_ops.h"

float r2_rem_000ec21c_op(GenSelf_000ec21c *self, s32 index)
{
  GenTable_000ec21c *table = GT_LOAD_P(GenTable_000ec21c, self->f_cc);

  if (index >= 0 && index < table->f_c)
    return r2_ext_000ecf4c(GT_LOAD_P(u8, table->f_8) + index * 8);
  return 0.0f;
}
