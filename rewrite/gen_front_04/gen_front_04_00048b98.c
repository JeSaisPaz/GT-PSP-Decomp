/* GT PSP EBOOT 0x00048b98 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00048b98(void *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  (void) value2;
  GenFrame_00048b98 frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x28, 4);
  gen_callee_80c959_00048590(result, 0, value3, value4, value5);
  frame.f_30[0] = result;
  return gen_callee_e7f6ce_00272ab4(value, frame.f_30);
}
