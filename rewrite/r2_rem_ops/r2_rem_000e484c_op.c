/* GT PSP EBOOT 0x000e484c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e484c_op(GenObj_rem_arg0_7f5ab3 *value, u32 value2, u32 value3, u32 value4)
{
  u8 result;
  GenObj_rem_000e484c_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000e484c_ptr, value->f_c);
  if (entry != 0)
  {
    if (((u8) value->f_10) != '\0')
    {
      return (u8) (0);
    }
    if (value->f_2b4 != '\0')
    {
      result = GT_LOAD_FN(GenVfn_000e484c_1, GT_LOAD_P(GenVt_000e484c_ptr, entry->f_0)->f_cc)(entry, ((void *) value) + 0x2b0, value2, value3, value4, value3);
      value->f_11 = result;
      return (u8) (value->f_11);
    }
  }
  return (u8) (0);
}
