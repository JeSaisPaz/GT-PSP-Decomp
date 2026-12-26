/* GT PSP EBOOT 0x00326d5c - leaf helper */
#include "gen_bulk2_2c_q.h"

void *gen_2c_q_00326d5c(GenObj_2c_q_arg0_570bc0 *object, s32 value2)
{
  GenFrame_00326d5c frame;
  s32 offset;
  s32 offset2;
  u32 state;
  state = (value2 + 0x1fU) >> 5;
  object->f_0 = value2;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  if (0x3fffffff < state)
  {
    gen_callee_003569c8();
  }
  offset2 = state * 4;
  offset = gen_callee_0035e344(offset2);
  object->f_c = offset + offset2;
  object->f_4 = offset;
  object->f_8 = offset;
  frame.f_2c[0] = 0;
  gen_callee_0044c3d4(offset, state, frame.f_2c, frame.f_30);
  object->f_8 = offset2 + object->f_4;
  return gt_ptr_from_u32(gen_callee_003268e0(object));
}
