/* GT PSP EBOOT 0x000a5920 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a5920_op(GenObj_rem_arg0_e51056 *value)
{
  GenObj_rem_000a5920_tmp *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_rem_000a5920_tmp, value->f_8);
  if (entry == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_00151dd0(entry->f_34, entry->f_c, value->f_4);
  return fvalue;
}
