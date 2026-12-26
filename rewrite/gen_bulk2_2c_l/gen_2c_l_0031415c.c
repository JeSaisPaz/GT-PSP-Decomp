/* GT PSP EBOOT 0x0031415c - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_0031415c(GenObj_2c_l_arg0_8e4d8e *value)
{
  u8 result;
  s32 state;
  void *handle;
  handle = ((void *) value) + 0x182c;
  gen_callee_00330888(handle);
  result = 0;
  state = gen_callee_00316844();
  if (state == 0)
  {
    state = value->f_1858 + 1;
    value->f_1858 = state;
    if (state != 1)
    {
      gen_callee_00330b2c(handle);
    }
    result = gen_callee_00316844();
    result = result ^ 1;
  }
  gen_callee_00330b24(handle);
  return (u8) (result);
}
