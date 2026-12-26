/* GT PSP EBOOT 0x0006747c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006747c(GenObj_front_06_arg0_2111a3 *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u32 *handle;
  s32 offset;
  offset = (((s32) value2) >> 5) * 4;
  if (value3 == '\0')
  {
    handle = ((void *) (((void *) GT_LOAD_P(void, value->f_4)) + offset)) + 0x32c;
    *handle = (*handle) & (~(1 << (value2 & 0x1f)));
  }
  else
    if ((-1) < ((s32) value2))
  {
    handle = ((void *) (((void *) GT_LOAD_P(void, value->f_4)) + offset)) + 0x32c;
    if (((s32) value2) < 0xe)
    {
      *handle = (*handle) | (1 << (value2 & 0x1f));
      return;
    }
  }
  return;
}
