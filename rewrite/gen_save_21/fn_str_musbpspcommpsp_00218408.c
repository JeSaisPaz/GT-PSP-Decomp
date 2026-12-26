/* GT PSP EBOOT 0x00218408 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_musbpspcommpsp_00218408(u8 *object, void *object2)
{
  GenFrame_00218408 frame;
  u32 result;
  u32 result2;
  gen_callee_16d70a_00218370(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6224);
  }
  result = gen_callee_806223_002180f4(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  result2 = gen_callee_316abc_0021811c(result);
  gen_callee_be5e01_00281b1c(&frame.f_20, result2);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
