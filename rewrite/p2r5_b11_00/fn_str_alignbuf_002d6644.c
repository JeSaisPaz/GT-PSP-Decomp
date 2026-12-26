/* GT PSP EBOOT 0x002d6644 - leaf helper */
#include "p2r5_b11_00.h"
void fn_str_alignbuf_002d6644(u32 value, s32 value2, s32 value3)
{
  LocalView_p2r5_b11_00_002d6644_tmp *object_ptr;
  s32 offset;
  s32 delta;
  object_ptr = fn_sgxbmg_78d2_002d5e74(value, gen_str_0048cc4c);
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_1c;
    delta = offset;
    if (0 < value2)
    {
      if (value2 == 0)
      {
        GenTrap();
      }
      delta = (((offset + value2) + (-1)) / value2) * value2;
    }
    offset = object_ptr->s32_20 - (delta - offset);
    if (0 < value3)
    {
      if (value3 == 0)
      {
        GenTrap();
      }
      offset = (offset / value3) * value3;
    }
    object_ptr->s32_34 = value3;
    object_ptr->s32_28 = delta;
    object_ptr->s32_2c = offset;
    object_ptr->s32_30 = value2;
  }
  return;
}
