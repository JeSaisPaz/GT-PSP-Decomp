/* GT PSP EBOOT 0x00234304 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00234304(u8 *object, u32 value2, s32 value3, s32 value4)
{
  GenFrame_00234304 frame;
  s32 offset;
  s32 offset2;
  float fvalue;
  (void) value2;
  if (1 < value3)
  {
    gen_callee_de4dd2_00281940(frame.f_28, value4);
    if (frame.f_28[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a9294);
    }
    offset = gen_callee_ba5d19_002815e8(frame.f_28[0]);
    gen_callee_5725f3_002579ec(frame.f_28);
    gen_callee_de4dd2_00281940(&frame.f_2c, value4 + 4);
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a9294);
    }
    offset2 = gen_callee_a04c57_002815e8(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    fvalue = (float) gen_callee_eaefb8_0031acfc((float) (offset2 - offset));
    gen_callee_be5e01_00281b1c(&frame.f_30, (s32) GenAddF(fvalue, (float) offset));
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
