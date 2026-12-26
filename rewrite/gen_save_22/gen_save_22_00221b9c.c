/* GT PSP EBOOT 0x00221b9c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00221b9c(u8 *object, s32 value2, GenObj_save_22_arg2_d70f25 *object3)
{
  GenFrame_00221b9c frame;
  GenObj_save_22_00221b9c_ptr *entry;
  float fvalue;
  float fvalue2;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00221b9c_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
    }
    fvalue = GT_LOAD_FN(GenVfn_00221b9c_1, GT_LOAD_P(GenVt_00221b9c_ptr, entry->f_0)->f_54)(entry);
    fvalue2 = (float) gen_callee_90b133_00344f04(fvalue, gen_arru8_0056550c);
    gen_callee_be5e01_00281b1c(frame.f_20, (s32) GenAddF(fvalue2, 0.5f));
    if (((void *) object) != frame.f_20)
    {
      gen_callee_421647_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
