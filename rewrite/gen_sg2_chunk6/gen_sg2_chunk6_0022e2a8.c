/* GT PSP EBOOT 0x0022e2a8 - leaf helper */
#include "gen_sg2_chunk6.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 gen_sg2_chunk6_0022e2a8(GenObj_sg2_chunk6_arg0_90c4b9 *object, const s8 *value2, s32 value3)
{
  u8 *buf;
  u32 word;
  s32 offset;
  s32 offset2;
  s32 offset3;
  buf = (u8 *) object;
  if (object->f_0 == '\0')
  {
    return 1;
  }
  if (value3 < 1)
  {
    offset2 = object->f_4;
    label_1:
    word = 1;
    buf[offset2 + 8] = '\0';
  }
  else
  {
    if (object->f_4 < 0x3ff)
    {
      offset3 = 0;
      offset = object->f_4;
      do
      {
        offset2 = offset + 1;
        buf[offset + 8] = (u8) value2[offset3];
        offset3 = offset3 + 1;
        object->f_4 = offset2;
        if (value3 == offset3)
          goto label_1;
        offset = offset2;
      }
      while (offset2 < 0x3ff);
    }
    word = 0;
    object->f_407 = '\0';
  }
  return word;
}
