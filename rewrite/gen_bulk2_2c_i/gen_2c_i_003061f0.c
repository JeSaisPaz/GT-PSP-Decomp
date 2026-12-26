/* GT PSP EBOOT 0x003061f0 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_003061f0(GenObj_2c_i_arg0_32e2cf *value, void *value2)
{
  GenFrame_003061f0 frame;
  void *handle;
  s32 state;
  u32 result;
  s32 state2;
  if (value->f_4 == 1)
  {
    handle = gen_callee_0030580c(value2);
    if (value->f_14 == 0)
    {
      return;
    }
    state2 = value->f_10;
    state = gen_callee_003049d4(handle);
    if (state2 != state)
    {
      return;
    }
    gen_callee_00304d30(handle, value->f_14_u32);
  }
  else
    if (value->f_4 == 2)
  {
    handle = gen_callee_0030580c(value2);
    state = gen_callee_00304898(handle);
    if (state == 0)
    {
      return;
    }
    result = gen_callee_00305a04(value2);
    state = gen_callee_003049d4(handle);
    gen_callee_0032c660(result, 0, value->f_8, value->f_c, gt_ptr_from_u32(*((u32 *) handle)), state, 1, 1, 0, 0);
  }
  frame.f_30 = 0xffffffff;
  frame.f_40 = 0x20;
  frame.f_3c = 0;
  frame.f_38 = 0;
  frame.f_34 = 0xffffffff;
  frame.f_28 = 0;
  frame.f_24 = 0;
  GT_STORE_P(frame.f_2c , value);
  gen_callee_00305538(&frame.f_40);
  return;
}
