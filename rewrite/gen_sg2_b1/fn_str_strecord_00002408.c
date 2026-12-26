/* GT PSP EBOOT 0x00002408 - leaf helper */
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

void fn_str_strecord_00002408(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_32b6a2 *object4)
{
  GenFrame_00002408 frame;
  s32 offset;
  GenObj_sg2_b1_00002408_ptr *entry;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_sg2_b1_00002408_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493da8);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    offset = GT_LOAD_FN(GenVfn_00002408_1, GT_LOAD_P(GenVt_00002408_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_33d091_00253854(frame.f_2c, value2);
    if (GT_LOAD_P(GenObj_sg2_b1_00002408_ptr, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493dd8);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00002408_ptr, frame.f_2c[0])->f_1c_ptr1);
    }
    if (entry == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002408_2, GT_LOAD_P(GenObj_sg2_b1_00002408_ptr, frame.f_2c[0])->f_18) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493dbc);
        entry = 0;
      }
      else
      {
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002408_2, GT_LOAD_P(GenObj_sg2_b1_00002408_ptr, frame.f_2c[0])->f_18)->f_c);
      }
    }
    gen_callee_3403e7_002579ec(frame.f_2c);
    if (entry->f_0_s32 != 0)
    {
      offset = offset + entry->f_4;
      entry->f_4 = offset;
      if (offset < 100)
      {
        if (offset < 0x3c)
        {
          if (offset < 0x1e)
          {
            if (0xe < offset)
            {
              entry->f_0_s32 = 3;
            }
          }
          else
          {
            entry->f_0_s32 = 2;
          }
        }
        else
        {
          entry->f_0_s32 = 1;
        }
      }
      else
      {
        entry->f_4 = 100;
        entry->f_0_s32 = 0;
      }
    }
    gen_callee_be5e01_00281b1c(&frame.f_30, entry->f_4);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
