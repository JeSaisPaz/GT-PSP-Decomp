/* GT PSP EBOOT 0x00221338 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00221338(u32 value, s32 value2, GenObj_save_22_arg2_32cc1c *object3)
{
  GenObj_save_22_00221338_ptr *entry;
  (void) value;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00221338_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
    }
    gen_data_00565510 = GT_LOAD_FN(GenVfn_00221338_1, GT_LOAD_P(GenVt_00221338_ptr, entry->f_0)->f_3c)(entry);
  }
  return;
}
