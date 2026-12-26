/* GT PSP EBOOT 0x00032124 - leaf helper */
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

u32 gen_sg2_b1_00032124(s32 *object, u32 value2, s32 value3, u32 value4, GenObj_sg2_b1_arg4_eb104c *value5)
{
  GenFrame_00032124 frame;
  s32 word;
  GenObj_sg2_b1_00032124_ptr *entry;
  u8 *handle;
  u32 *handle2;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_0f94bd_00294c1c(frame.f_28, 2);
    handle2 = (void *) GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00032124_3, GT_LOAD_P(GenObj_sg2_b1_00032124_ptr, frame.f_28[0])->f_14);
    gen_callee_3d8a37_00283eec(&frame.f_2c, GenBitsF32(value5->f_4));
    if (handle2 != (&frame.f_2c))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_2c);
    }
    gen_callee_3403e7_002579ec(&frame.f_2c);
    handle = (void *) ((GenObj_sg2_b1_GenObjNest_00032124_3 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00032124_3, GT_LOAD_P(GenObj_sg2_b1_00032124_ptr, frame.f_28[0])->f_14)) + 4));
    gen_callee_3d8a37_00283eec(&frame.f_30, GenBitsF32(value5->f_8));
    if (((void *) handle) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    if (((void *) object) != frame.f_28)
    {
      gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b1_00032124_ptr, frame.f_28[0]));
    }
    return gen_callee_3403e7_002579ec(frame.f_28);
  }
  else
  {
    gen_callee_4b1528_00294674(frame.f_28, value4);
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00032124_3, GT_LOAD_P(GenObj_sg2_b1_00032124_ptr, frame.f_28[0])->f_14)->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00497798);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00032124_1, GT_LOAD_P(GenVt_00032124_ptr, entry->f_0)->f_54)(entry));
    value5->f_4 = result;
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00032124_3, GT_LOAD_P(GenObj_sg2_b1_00032124_ptr, frame.f_28[0])->f_14)->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00497798);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00032124_1, GT_LOAD_P(GenVt_00032124_ptr, entry->f_0)->f_54)(entry));
    value5->f_8 = result;
    return gen_callee_3403e7_002579ec(frame.f_28);
  }
}
