/* GT PSP EBOOT 0x00031e1c - leaf helper */
#include "gen_front_02.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracesound_00031e1c(u32 *object, u32 value2, s32 value3, GenObj_front02_arg3_8d2698 *object4)
{
  GenFrame_00031e1c frame;
  GenObj_front02_00031e1c_ptr *entry;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_00031bd8(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front02_GenObjNest_00031e1c_1, frame.f_20) == 0)
    {
      gen_callee_00257b7c(gen_str_004977b8);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_front02_GenObjNest_00031e1c_1, frame.f_20)->f_1c;
    }
    gen_callee_00283eec(&frame.f_1c, GenBitsF32(result));
    if (object != (&frame.f_1c))
    {
      gen_callee4_00257ad8(object, frame.f_1c);
    }
    gen_callee_002579ec(&frame.f_1c);
    return gen_callee_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_00031bd8(frame.f_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front02_GenObjNest_00031e1c_1, frame.f_18[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_004977b8);
      entry = GT_LOAD_P(GenObj_front02_00031e1c_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_front02_00031e1c_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00031e1c_1, GT_LOAD_P(GenVt_00031e1c_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_front02_GenObjNest_00031e1c_1, frame.f_18[0])->f_1c = result;
    return gen_callee_002579ec(frame.f_18);
  }
}
