/* GT PSP EBOOT 0x00002558 - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void fn_str_strecord_00002558(u32 value, u32 value2, s32 value3, GenObj_sg2_b1_arg3_7f1249 *object4)
{
  GenFrame_00002558 frame;
  s32 result;
  s32 word;
  GenObj_sg2_b1_00002558_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_sg2_b1_00002558_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493da8);
      result = 0;
    }
    else
    {
      (void) result;
    }
    result = GT_LOAD_FN(GenVfn_00002558_1, GT_LOAD_P(GenVt_00002558_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_33d091_00253854(frame.f_20, value2);
    if (GT_LOAD_P(GenObj_sg2_b1_00002558_ptr, frame.f_20[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493dd8);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00002558_ptr, frame.f_20[0])->f_1c_ptr1);
    }
    if (entry == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002558_2, GT_LOAD_P(GenObj_sg2_b1_00002558_ptr, frame.f_20[0])->f_18) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493dbc);
        entry = 0;
      }
      else
      {
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002558_2, GT_LOAD_P(GenObj_sg2_b1_00002558_ptr, frame.f_20[0])->f_18)->f_c);
      }
    }
    gen_callee_3403e7_002579ec(frame.f_20);
    word = *((s32 *) ((s32 *) (((u8 *) gen_arrs32_00483cec) + (result * 4))));
    entry->f_0_s32 = result;
    entry->f_4 = word;
  }
  return;
}
