/* GT PSP EBOOT 0x00300a40 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00300a40(GenObj_2c_retry_arg0_da9eb6 *value, GenObj_2c_retry_arg1_f4b48a *value2, u32 value3)
{
  s16 state;
  GenObj_2c_retry_00300a40_tmp *entry;
  if ((-1) < value2->f_ec)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_00300a40_tmp, value->f_44)) + (value2->f_ec * 8);
    while (entry != 0)
    {
      if (entry->f_2 < 0)
      {
        gen_callee_68ce54_003006c0(value, value2, entry, value3, value3);
        state = entry->f_6;
      }
      else
      {
        gen_callee_40a612_003007d0(value, value2, (s32) entry->f_2, entry, gt_ptr_from_u32(value3));
        state = entry->f_6;
      }
      if (state < 0)
      {
        return;
      }
      entry = ((void *) GT_LOAD_P(GenObj_2c_retry_00300a40_tmp, value->f_44)) + (state * 8);
    }

  }
  return;
}
