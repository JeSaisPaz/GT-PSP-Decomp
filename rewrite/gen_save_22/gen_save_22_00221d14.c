/* GT PSP EBOOT 0x00221d14 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00221d14(u8 *object, s32 value2, GenObj_save_22_arg2_c98114 *object3)
{
  GenFrame_00221d14 frame;
  GenObj_save_22_00221d14_ptr *entry;
  float fvalue;
  float fvalue2;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00221d14_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
    }
    fvalue = GT_LOAD_FN(GenVfn_00221d14_1, GT_LOAD_P(GenVt_00221d14_ptr, entry->f_0)->f_54)(entry);
    fvalue2 = (float) gen_callee_f2409f_00344f54(fvalue, gen_arru8_0056550c);
    gen_callee_b1b8e1_00283eec(frame.f_20, GenAddF(fvalue2, 0.5f));
    if (((void *) object) != frame.f_20)
    {
      gen_callee_421647_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
