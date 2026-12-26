/* GT PSP EBOOT 0x00314088 - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00314088(GenObj_2c_l_arg0_bd9dd3 *value)
{
  s32 state;
  void *handle;
  handle = ((void *) value) + 0x182c;
  gen_callee_00330888(handle);
  state = gen_callee_00316844();
  if (state == 0)
  {
    if (value->f_1858 != 0)
    {
      value->f_1858 = value->f_1858 + (-1);
      gen_callee_00330c1c(((u8 *) value) + 0x182c);
    }
  }
  else
  {
    value->f_1858_u32 = 0;
    gen_callee_00330ca0(handle);
  }
  return gen_callee_00330b24(handle);
}
