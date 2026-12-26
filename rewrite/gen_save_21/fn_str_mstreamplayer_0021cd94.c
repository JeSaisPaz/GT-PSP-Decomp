/* GT PSP EBOOT 0x0021cd94 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mstreamplayer_0021cd94(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_a88fa9 *object4)
{
  GenFrame_0021cd94 frame;
  GenObj_save_21_0021cd94_ptr *entry;
  float fvalue;
  (void) value;
  fvalue = GenBitsF32((u32) 0);
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021cd94_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a67ec);
    }
    fvalue = GT_LOAD_FN(GenVfn_0021cd94_1, GT_LOAD_P(GenVt_0021cd94_ptr, entry->f_0)->f_54)(entry);
  }
  gen_callee_d395f6_0021ccc8(frame.f_30, value2);
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a67f4);
  }
  gen_callee_b03af5_0021c9a4(fvalue, frame.f_30[0]);
  return gen_callee_5725f3_002579ec(frame.f_30);
}
