/* GT PSP EBOOT 0x00048d28 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00048d28(void *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value2;
  GenFrame_00048d28 frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x28, 4);
  gen_callee_67b6b8_00048664(result, 0, value3, value4, value5, value6);
  frame.f_30[0] = result;
  gen_callee_e7f6ce_00272ab4(value, frame.f_30);
  return;
}
