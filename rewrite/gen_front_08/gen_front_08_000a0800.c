/* GT PSP EBOOT 0x000a0800 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000a0800(s32 value)
{
  u16 *handle;
  u32 word;
  handle = gen_callee_9800ca_000a66d8(value + 0x270);
  word = 0;
  if (handle != 0)
  {
    word = ((*handle) & 0x3f) >> 5;
  }
  return word;
}
