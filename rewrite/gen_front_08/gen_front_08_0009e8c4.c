/* GT PSP EBOOT 0x0009e8c4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009e8c4(u32 value, u32 value2, u32 value3)
{
  GenFrame_0009e8c4 frame;
  u32 result;
  gen_callee_282950_000a39ac(frame.f_20, 0);
  gen_callee_725588_000a1820(frame.f_20, value3);
  result = gen_callee_49a625_0009e898(value, value2, frame.f_20);
  gen_callee_7ab1f8_000a3548(frame.f_20);
  return result;
}
