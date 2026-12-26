/* GT PSP EBOOT 0x0022f228 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_save_22_0022f228(s32 value)
{
  s32 offset;
  offset = gen_callee_74bb5b_0031740c(value + 0x14);
  return GenSrem(offset + 2, 7);
}
