/* GT PSP EBOOT 0x002d6dc8 - leaf helper */
#include "p2r9g_b11_00.h"
s32 p2r9g_p2r9g_b11_00_002d6dc8(u32 value, s32 value2, s32 value3, s32 value4)
{
  s32 state;
  s32 status;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  void *temp_ptr;
  state = fn_sgxbmg_5d39_002d5e74(value, gen_arru8_0048cce4);
  offset = 0;
  if ((state != 0) && ((offset = 0, 0 < value4)))
  {
    state = value2;
    do
    {
      status = fn_str_getlinearleft_002d6b7c(value, state);
      delta = value4 - offset;
      temp_ptr = (void *) ((__INTPTR_TYPE__) (value3 + offset));
      if (status <= delta)
      {
        delta = fn_str_getlinearleft_002d6b7c(value, state);
      }
      if (delta < 1)
        break;
      offset = offset + delta;
      aux_ptr = (void *) fn_str_gettailofs_002d6a34(value, state);
      FUN_00375a88(temp_ptr, aux_ptr, delta);
      state = value2 + offset;
    }
    while (offset < value4);
  }
  return offset;
}
