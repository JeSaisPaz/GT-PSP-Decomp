/* GT PSP EBOOT 0x0022f7f8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_22_0022f7f8(void *value, u32 value2)
{
  GenFrame_0022f7f8 frame;
  u32 result;
  result = gen_callee_9a0284_0022f148(value2);
  gen_callee_de2feb_002ba090(result, frame.f_5f, 0x40);
  gen_callee_b22c20_00381eb8(value, frame.f_5f, &frame.f_60);
  return value;
}
