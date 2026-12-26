/* GT PSP EBOOT 0x00094254 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_00094254(s32 value)
{
  s32 offset;
  offset = gen_callee_e94a4f_00092fb8(value + 0x20);
  return offset + 0x80;
}
