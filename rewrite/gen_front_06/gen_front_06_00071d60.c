/* GT PSP EBOOT 0x00071d60 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00071d60(GenObj_front_06_arg0_a33b84 *value, u32 value2)
{
  u32 result;
  GenObj_front_06_00071d60_ptr *entry;
  result = gen_callee_a5796d_00071ad8(value, value2);
  entry = GT_LOAD_P(GenObj_front_06_00071d60_ptr, value->f_4);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00071d60_1, GT_LOAD_P(GenVt_00071d60_ptr, entry->f_0)->f_8)(entry);
  }
  return result;
}
