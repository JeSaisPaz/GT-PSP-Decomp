/* GT PSP EBOOT 0x000a59e0 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a59e0_op(GenObj_rem_arg0_87fd06 *value)
{
  GenObj_rem_000a59e0_tmp *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_rem_000a59e0_tmp, value->f_8);
  if (entry == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_00151140(entry->f_34, entry->f_c, value->f_4);
  return fvalue;
}
