/* GT PSP EBOOT 0x00234540 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00234540(u32 *object, u32 value2, s32 value3, s32 value4)
{
  GenFrame_00234540 frame;
  s32 result;
  float fvalue;
  float fvalue2;
  if (value3 < 2)
  {
    gen_callee_9b0f69_00234038(&frame.f_50, gt_ptr_from_u32(value2));
    if (frame.f_50 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a929c);
    }
    gen_callee_b5d1dd_0027f160(&frame.f_4c, gen_callee_91622c_0031aef0(frame.f_50 + 0x14));
    if (object != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    return gen_callee_5725f3_002579ec(&frame.f_50);
  }
  else
  {
    gen_callee_de4dd2_00281940(frame.f_3c, value4);
    if (frame.f_3c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a9294);
    }
    result = gen_callee_ba5d19_002815e8(frame.f_3c[0]);
    gen_callee_5725f3_002579ec(frame.f_3c);
    gen_callee_de4dd2_00281940(&frame.f_40, value4 + 4);
    if (frame.f_40 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a9294);
    }
    fvalue = GenBitsF32((u32) gen_callee_a04c57_002815e8(frame.f_40));
    gen_callee_5725f3_002579ec(&frame.f_40);
    gen_callee_956531_00234038(&frame.f_48, value2);
    fvalue2 = (float) result;
    if (frame.f_48 == 0)
    {
      gen_callee_af4c2e_00257b7c(gen_str_004a929c);
      fvalue2 = (float) result;
    }
    fvalue2 = (float) gen_callee_45b88e_0031afbc(fvalue2, (float) fvalue, frame.f_48 + 0x14);
    gen_callee_be5e01_00281b1c(&frame.f_44, (s32) fvalue2);
    if (object != (&frame.f_44))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_44);
    }
    gen_callee_3403e7_002579ec(&frame.f_44);
    return gen_callee_5725f3_002579ec(&frame.f_48);
  }
}
