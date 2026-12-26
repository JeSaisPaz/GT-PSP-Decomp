/* GT PSP EBOOT 0x00009148 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00009148(GenObj_front_arg0_5f5451 *value, s8 *object2)
{
  GenFrame_00009148 frame;
  s32 state;
  u32 result;
  u32 result2;
  result = value->f_4;
  gen_callee2_00381eb8(frame.f_1c, ((void *) object2) + ((*object2) == '/'), frame.f_1f);
  result2 = gen_callee_0019f3f0(result, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  return result2;
}
