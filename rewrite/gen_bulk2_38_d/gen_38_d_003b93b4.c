/* GT PSP EBOOT 0x003b93b4 - leaf helper */
#include "gen_bulk2_38_d.h"

u32 gen_38_d_003b93b4(GenObj_38_d_arg0_322245 *value, u32 value2)
{
  s32 state;
  void *handle;
  handle = ((void *) value) + 0x6c;
  gen_callee_00330888(handle);
  gen_callee_00328e7c(((void *) value) + 8, value2);
  state = gen_callee_003291a8(((void *) value) + 8);
  if (state == value->f_68)
  {
    gen_callee_00330ca0(handle);
  }
  return gen_callee_00330b24(handle);
}
