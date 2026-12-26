/* GT PSP EBOOT 0x000ad8d8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ad8d8_op(s32 value, GenObj_rem_arg1_2971d8 *object2)
{
  GenObj_rem_000ad8d8_tmp *entry;
  if (object2 != 0)
  {
    entry = GT_LOAD_FN(GenVfn_000ad8d8_1, GT_LOAD_P(GenVt_000ad8d8_object2, object2->f_0)->f_24)(object2, object2);
    if (entry != 0)
    {
      gen_callee_002edde0(entry->f_20, value + 4, 0x4000);
      return;
    }
  }
  return;
}
