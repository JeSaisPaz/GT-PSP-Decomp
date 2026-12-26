/* GT PSP EBOOT 0x000b0860 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b0860_op(GenObj_rem_GenObjNest_000b0860_1 *value, GenObj_rem_arg1_0e669a *object2)
{
  GenObj_rem_000b0860_tmp *entry;
  entry = GT_LOAD_P(GenObj_rem_000b0860_tmp, value->f_28);
  object2->f_0 = r2_bits_f32(entry->f_3c);
  object2->f_4 = r2_bits_f32(entry->f_40);
  return;
}
