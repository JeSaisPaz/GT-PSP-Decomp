/* GT PSP EBOOT 0x000595b0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_000595b0(u8 *value)
{
  s8 *handle;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  offset = 0;
  do
  {
    handle = (void *) (value + 0x40);
    offset = offset + 1;
    value = value + 1;
    offset2 = offset2 + ((u32) ((*handle) == '\x01'));
  }
  while (offset != 2);
  return offset2;
}
