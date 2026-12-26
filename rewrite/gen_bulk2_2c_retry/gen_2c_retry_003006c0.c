/* GT PSP EBOOT 0x003006c0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_003006c0(GenObj_2c_retry_arg0_063949 *value, u32 value2, GenObj_2c_retry_arg2_eaf14e *value3, GenObj_2c_retry_arg3_52bf36 *object4)
{
  s16 state;
  GenObj_2c_retry_003006c0_tmp *entry;
  if ((-1) < value3->f_4)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_003006c0_tmp, value->f_60)) + (value3->f_4 * 0x54);
    while (entry != 0)
    {
      if (entry->f_50 < 3)
      {
        GT_LOAD_FN(GenVfn_003006c0_1, GT_LOAD_P(GenVt_003006c0_object4, object4->f_0)->f_c)(gt_fpu_from_bits(entry->f_34), gt_fpu_from_bits(entry->f_24), gt_fpu_from_bits(entry->f_2c), object4, value2, ((void *) entry) + 0xc, entry);
        state = entry->f_52;
      }
      else
      {
        state = entry->f_52;
      }
      if (state < 0)
      {
        return;
      }
      entry = ((void *) GT_LOAD_P(GenObj_2c_retry_003006c0_tmp, value->f_60)) + (state * 0x54);
    }

  }
  return;
}
