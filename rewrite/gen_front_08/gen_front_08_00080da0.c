/* GT PSP EBOOT 0x00080da0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080da0(GenObj_front_08_arg0_f12cef *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 offset;
  u32 *handle;
  handle = (void *) (((void *) value) + 0x198);
  if (value2 == '\0')
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      *handle = 0;
      handle = ((void *) handle) + 4;
    }
    while (offset != 0x20);
    return;
  }
  offset = 0;
  do
  {
    offset = offset + 1;
    *handle = 0xffffffff;
    handle = ((void *) handle) + 4;
  }
  while (offset != 0x1f);
  value->f_214 = 0xffffffff;
  return;
}
