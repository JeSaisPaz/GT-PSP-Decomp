/* GT PSP EBOOT 0x002d69d8 - leaf helper */
#include "p2r5_b11_00.h"
s32 fn_str_getheadofs_002d69d8(u32 value, s32 value2)
{
  LocalView_p2r5_b11_00_002d69d8_tmp *object_ptr;
  s32 word;
  object_ptr = fn_sgxbmg_78d2_002d5e74(value, gen_str_0048cc94);
  word = 0;
  if (object_ptr != 0)
  {
    if (object_ptr->s32_2c == 0)
    {
      GenTrap();
    }
    word = object_ptr->s32_28 + GenSrem(object_ptr->s32_38 + value2, object_ptr->s32_2c);
  }
  return word;
}
