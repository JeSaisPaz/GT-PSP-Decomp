/* GT PSP EBOOT 0x00071cd0 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 gen_sg2_b3_00071cd0(u32 value)
{
  GenObj_sg2_b3_00071cd0_tmp *entry;
  s8 *handle;
  s8 buffer[1024];
  s32 offset;
  entry = gen_callee_dbb57e_003756c4();
  gen_callee_190565_00374180(buffer, 0x400, GT_LOAD_P(s32, entry->f_4));
  offset = gen_callee_b6f245_00331f60(buffer);
  handle = buffer + offset;
  if (((*handle) < '!') && (buffer < handle))
  {
    *handle = '\0';
    while (1)
    {
      handle = (s8 *) (((u8 *) handle) + (-1));
      if ((' ' < (*handle)) || (handle <= buffer))
        break;
      *handle = '\0';
    }

  }
  return gen_callee_3c71f9_00071ad8(value, buffer);
}
