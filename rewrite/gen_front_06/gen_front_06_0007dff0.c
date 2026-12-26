/* GT PSP EBOOT 0x0007dff0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007dff0(GenObj_front_06_arg0_103b5c *value)
{
  GenObj_front_06_0007dff0_ptr *entry;
  u32 result;
  result = 0;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_front_06_0007dff0_ptr, value->f_c)->f_4c_ptr1);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_0007dff0_1, GT_LOAD_P(GenVt_0007dff0_ptr, entry->f_0)->f_20)(entry);
  }
  return result;
}
