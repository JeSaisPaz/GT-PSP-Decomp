/* GT PSP EBOOT 0x0009d9cc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009d9cc(u32 value, s32 value2)
{
  s32 offset;
  (void) value;
  offset = gen_callee_624a2f_0009d978();
  return value2 + offset;
}
