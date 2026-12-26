/* GT PSP EBOOT 0x002346e8 - leaf helper */
#include "gen_sg2_b6.h"
#include "../include/gt_fpu.h"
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

u32 gen_sg2_b6_002346e8(u32 *object, u32 value2, s32 value3, s32 value4)
{
  GenFrame_002346e8 frame;
  s32 word;
  float fvalue;
  u32 result;
  GenVt_002346e8_tmp *entry;
  if (value3 < 2)
  {
    gen_callee_9b0f69_00234038(&frame.f_50, gt_ptr_from_u32(value2));
    if (frame.f_50 == 0)
    {
      gen_callee_258272_00257b7c(gen_str_004a929c);
    }
    fvalue = gen_callee_70cf59_0031afbc(0.0f, 1.0f, frame.f_50 + 0x14);
    gen_callee_b1b8e1_00283eec(&frame.f_4c, fvalue);
    if (object != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    return gen_callee_5725f3_002579ec(&frame.f_50);
  }
  else
  {
    gen_callee_ba67f3_00283cd8(frame.f_3c, value4);
    if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002346e8_1, frame.f_3c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a92a4);
      word = 0;
    }
    else
    {
      word = GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002346e8_1, frame.f_3c[0])->f_0;
    }
    fvalue = GT_LOAD_FN(GenVfn_002346e8_1, GT_LOAD_P(GenVt_002346e8_tmp, *((GT_PTR32(void) *) (void *) (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002346e8_1, frame.f_3c[0]))))->f_54)(GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002346e8_1, frame.f_3c[0]));
    gen_callee_3403e7_002579ec(frame.f_3c);
    gen_callee_ba67f3_00283cd8(&frame.f_40, value4 + 4);
    if (GT_LOAD_P(GenObj_sg2_b6_002346e8_obj1, frame.f_40) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a92a4);
    }
    entry = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b6_002346e8_obj1, frame.f_40)))[0]);
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002346e8_1, entry->f_54)(GT_LOAD_P(GenObj_sg2_b6_002346e8_obj1, frame.f_40)));
    gen_callee_3403e7_002579ec(&frame.f_40);
    gen_callee_956531_00234038(&frame.f_48, value2);
    if (frame.f_48 == 0)
    {
      gen_callee_af4c2e_00257b7c(gen_str_004a929c);
    }
    fvalue = gen_callee_28eda7_0031afbc(fvalue, gt_fpu_from_bits(result), frame.f_48 + 0x14);
    gen_callee_b1b8e1_00283eec(&frame.f_44, fvalue);
    if (object != (&frame.f_44))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_44);
    }
    gen_callee_3403e7_002579ec(&frame.f_44);
    return gen_callee_5725f3_002579ec(&frame.f_48);
  }
}
