/* GT PSP EBOOT 0x0022fbd4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022fbd4(u8 *object, void *object2)
{
  GenFrame_0022fbd4 frame;
  u64 value;
  gen_callee_2335c1_0022f604(frame.f_2c, object2);
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8cec);
  }
  value = gen_callee_634201_00317668(frame.f_2c[0] + 0x14);
  gen_callee_5725f3_002579ec(frame.f_2c);
  gen_callee_b5d1dd_0027f160(&frame.f_30, value);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  return gen_callee_3403e7_002579ec(&frame.f_30);
}
