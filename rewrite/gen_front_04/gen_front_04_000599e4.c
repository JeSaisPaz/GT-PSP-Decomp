/* GT PSP EBOOT 0x000599e4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_000599e4(u8 *value)
{
  s32 *handle;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  offset = 0;
  do
  {
    handle = (void *) (value + 0x118);
    offset = offset + 1;
    value = value + 4;
    offset2 = offset2 + ((u32) ((*handle) != (-1)));
  }
  while (offset != 2);
  return offset2;
}
