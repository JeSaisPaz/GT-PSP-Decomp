/* GT PSP EBOOT 0x002d6cc8 - leaf helper */
#include "p2r9g_b11_00.h"
s32 p2r9g_p2r9g_b11_00_002d6cc8(u32 value, s32 value2, s32 value3)
{
  s32 state;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  void *temp_ptr;
  state = fn_sgxbmg_5d39_002d5e74(value, gen_arru8_0048cce4);
  offset = 0;
  if ((state != 0) && ((offset = 0, 0 < value3)))
  {
    do
    {
      state = fn_str_getlinearleft_002d6b3c(value);
      delta = value3 - offset;
      temp_ptr = (void *) ((__INTPTR_TYPE__) (value2 + offset));
      if (state <= delta)
      {
        delta = fn_str_getlinearleft_002d6b3c(value);
      }
      if (delta < 1)
        break;
      offset = offset + delta;
      aux_ptr = (void *) FUN_002d69a0(value);
      FUN_00375a88(temp_ptr, aux_ptr, delta);
      FUN_002d686c(value, delta);
    }
    while (offset < value3);
  }
  return offset;
}
