/* GT PSP EBOOT 0x000ccd78 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ccd78_op(GenObj_rem_arg0_86c00a *value, u32 value2, u32 value3)
{
  u8 result;
  GenObj_rem_000ccd78_ptr *entry;
  (void) value2;
  value->f_59 = value->f_58;
  entry = gen_callee_9010a6_000d8d28(value3, value2);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_000ccd78_1, GT_LOAD_P(GenVt_000ccd78_ptr, entry->f_0)->f_20)(entry);
    value->f_58 = result;
  }
  return;
}
