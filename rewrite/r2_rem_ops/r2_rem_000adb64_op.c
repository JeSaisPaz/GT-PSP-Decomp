/* GT PSP EBOOT 0x000adb64 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000adb64_op(GenObj_rem_GenObjNest_000adb64_1 *value, u32 value2)
{
  u32 result;
  GenObj_rem_000adb64_tmp2 *entry2;
  u32 result2;
  GenObj_rem_000adb64_ptr2 *entry3;
  entry3 = GT_LOAD_P(void, value->f_2e4);
  if (entry3 != GT_LOAD_P(void, value->f_2ec))
  {
    entry2 = GT_LOAD_P(GenObj_rem_000adb64_tmp2, entry3->f_0);
    while (1)
    {
      entry3 = ((void *) entry3) + 4;
      result2 = entry2->f_14;
      result = gen_callee_000b04a4(entry2);
      gen_callee_000db13c(entry2->f_10, entry2->f_14);
      gen_callee_000b0108(gt_ptr_from_u32(value2), result2, result);
      if (GT_LOAD_P(void, value->f_2ec) == entry3)
        break;
      entry2 = GT_LOAD_P(GenObj_rem_000adb64_tmp2, entry3->f_0);
    }

  }
  return;
}
