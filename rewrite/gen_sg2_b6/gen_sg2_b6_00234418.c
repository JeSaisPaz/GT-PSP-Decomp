/* GT PSP EBOOT 0x00234418 - leaf helper */
#include "gen_sg2_b6.h"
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

u32 gen_sg2_b6_00234418(u8 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00234418 frame;
  u32 result;
  GenVt_00234418_tmp2 *entry;
  if (value3 < 1)
  {
    gen_callee_9b0f69_00234038(&frame.f_3c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00234418_1, frame.f_3c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a929c);
      frame.f_30 = 0x24c638e4;
    }
    else
    {
      frame.f_30 = GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00234418_1, frame.f_3c)->f_9d8;
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    gen_callee_be5e01_00281b1c(&frame.f_40, frame.f_30);
    if (((void *) object) != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_40);
    }
    return gen_callee_3403e7_002579ec(&frame.f_40);
  }
  else
  {
    gen_callee_de4dd2_00281940(&frame.f_34, value4);
    if (GT_LOAD_P(GenObj_sg2_b6_00234418_obj1, frame.f_34) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a9294);
    }
    entry = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b6_00234418_obj1, frame.f_34)))[0]);
    result = GT_LOAD_FN(GenVfn_00234418_1, entry->f_3c)(GT_LOAD_P(GenObj_sg2_b6_00234418_obj1, frame.f_34));
    gen_callee_3403e7_002579ec(&frame.f_34);
    gen_callee_956531_00234038(&frame.f_38, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a929c);
    }
    gen_callee_5ec96f_0031ad7c(frame.f_38 + 0x14, result);
    return gen_callee_5725f3_002579ec(&frame.f_38);
  }
}
