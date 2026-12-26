/* GT PSP EBOOT 0x0030a284 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030a284(GenObj_2c_j_arg0_f9d8de *value)
{
  s8 state;
  void *handle;
  handle = ((void *) value) + 4;
  gen_callee_00330888(handle);
  if (value->f_a4 != 3)
  {
    value->f_a4_u32 = 3;
    gen_callee_00330ca0(handle);
  }
  if (GT_LOAD_P(void, value->f_58) != 0)
  {
    gen_callee_0030a5b8(GT_LOAD_P(void, value->f_58), value);
  }
  state = value->f_68;
  gen_callee2_00330b24(handle);
  if (state == '\0')
  {
    return;
  }
  gen_callee_00309eb0(value);
  return;
}
