/* GT PSP EBOOT 0x000b7b68 - check record type and flag bit */
#include "r2_rem_ops.h"

u32 r2_rem_000b7b68_op(u32 unused, GenSelf_000b7b68 *self)
{
  GenRecord_000b7b68 *record = GT_LOAD_P(GenRecord_000b7b68, self->f_24);

  (void)unused;
  if (record->f_a5 == 9 && (record->f_2 & 8) != 0)
    return 1;
  return 0;
}
