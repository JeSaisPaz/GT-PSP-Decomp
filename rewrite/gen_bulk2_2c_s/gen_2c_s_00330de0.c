/* GT PSP EBOOT 0x00330de0 - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_00330de0(u32 value)
{
  s32 offset;
  s32 offset2;
  u32 offset3;
  offset3 = 0x2b;
  if ((value < 0x800) && ((offset3 = (value - 1) >> 2, 0x68 < value)))
  {
    offset3 = 0x19;
    offset2 = 0x2b;
    offset = 0x22;
    do
    {
      if ((*((u16 *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) gen_arru16_0048fb4c)))))))))))) + (offset * 2)))) < value)
      {
        offset3 = offset + 1;
      }
      else
      {
        offset2 = offset;
      }
      offset = ((s32) (offset3 + offset2)) >> 1;
    }
    while (((s32) offset3) < offset2);
  }
  return offset3;
}
