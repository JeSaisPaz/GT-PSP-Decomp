/* GT PSP EBOOT 0x000b060c - check record mode and active flag */
#include "r2_rem_ops.h"

u32 r2_rem_000b060c_op(GenSelf_000b060c *self)
{
  GenRecord_000b060c *record = GT_LOAD_P(GenRecord_000b060c, self->f_c);

  if (record->f_3 == 2 || record->f_e != 0)
    return 1;
  return 0;
}
