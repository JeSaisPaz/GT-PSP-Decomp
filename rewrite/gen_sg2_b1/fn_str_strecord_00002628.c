/* GT PSP EBOOT 0x00002628 - leaf helper */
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

void fn_str_strecord_00002628(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_784ecb *object4)
{
  GenFrame_00002628 frame;
  s32 offset;
  GenObj_sg2_b1_00002628_tmp2 *entry;
  GenObj_sg2_b1_00002628_ptr *entry2;
  if (0 < value3)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b1_00002628_ptr, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493da8);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    offset = GT_LOAD_FN(GenVfn_00002628_1, GT_LOAD_P(GenVt_00002628_ptr, entry2->f_0)->f_3c)(entry2);
    gen_callee_33d091_00253854(frame.f_2c, value2);
    if (GT_LOAD_P(GenObj_sg2_b1_00002628_tmp2, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493dd8);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00002628_tmp2, frame.f_2c[0])->f_1c_ptr1);
    }
    if (entry == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002628_2, GT_LOAD_P(GenObj_sg2_b1_00002628_tmp2, frame.f_2c[0])->f_18) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493dbc);
        entry = 0;
      }
      else
      {
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002628_2, GT_LOAD_P(GenObj_sg2_b1_00002628_tmp2, frame.f_2c[0])->f_18)->f_c_ptr);
      }
    }
    gen_callee_3403e7_002579ec(frame.f_2c);
    offset = offset + entry->f_8;
    entry->f_8 = offset;
    if (10000 < offset)
    {
      entry->f_8_u32 = 10000;
    }
    gen_callee_be5e01_00281b1c(&frame.f_30, entry->f_8);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
