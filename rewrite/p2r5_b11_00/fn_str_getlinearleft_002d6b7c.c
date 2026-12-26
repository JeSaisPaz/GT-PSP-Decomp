/* GT PSP EBOOT 0x002d6b7c - leaf helper */
#include "p2r5_b11_00.h"
s32 fn_str_getlinearleft_002d6b7c(u32 value, s32 value2)
{
  LocalView_p2r5_b11_00_002d6b7c_tmp *object_ptr;
  s32 state;
  s32 offset;
  object_ptr = fn_sgxbmg_78d2_002d5e74(value, gen_str_0048cccc);
  offset = 0;
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_2c;
    if (offset == 0)
    {
      GenTrap();
    }
    state = object_ptr->s32_40 - value2;
    offset = offset - GenSrem(object_ptr->s32_3c + value2, offset);
    if (state < offset)
    {
      offset = state;
    }
  }
  return offset;
}
