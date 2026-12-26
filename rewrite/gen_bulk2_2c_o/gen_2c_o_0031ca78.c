/* GT PSP EBOOT 0x0031ca78 - leaf helper */
#include "gen_bulk2_2c_o.h"

void *gen_2c_o_0031ca78(void *value, GenObj_2c_o_arg1_cbb241 *value2)
{
  GenFrame_0031ca78 frame;
  u32 state;
  u32 result;
  u32 result2;
  u32 offset;
  offset = (u32) value2->f_2;
  state = offset - 1;
  if ((6 < state) && ((state = 0, (offset - 0x10) < 0x38)))
  {
    state = ((u32) (offset - 0x10)) % 7;
  }
  result = gen_callee_0031d894(value2);
  gen_callee_0031d7a0(frame.f_50);
  result2 = 0x4b;
  if (0x37 < (offset - 0x10))
  {
    result2 = 0;
  }
  frame.f_4c = 0x4b;
  if ((state != 0) || ((result2 = 0, offset == 0x48)))
  {
    gen_callee_0031d7ac(frame.f_50, result, 0x4b, result2, 0);
  }
  gen_callee_0031d5b8(value, state, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value2))))))))))))) + 4, frame.f_50, 0);
  return value;
}
