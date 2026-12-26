/* GT PSP EBOOT 0x0032032c - leaf helper */
#include "gen_bulk2_2c_p.h"

s32 gen_2c_p_0032032c(GenObj_2c_p_arg0_0ca5b8 *value, s32 value2, s32 value3)
{
  s8 state;
  s32 offset;
  void *handle;
  s32 offset2;
  offset2 = 0;
  handle = ((u8 *) value) + 0x1c;
  while (gen_callee2_003304e0(handle), value->f_9c == '\0')
  {
    offset = gen_callee_00320b4c(value, value2, value3);
    value3 = value3 - offset;
    offset2 = offset2 + offset;
    if (value3 == 0)
      break;
    state = value->f_9c;
    value2 = value2 + (offset * value->f_14);
    gen_callee_0033057c(handle);
    if ((state == '\0') || (offset == 0))
    {
      gen_callee_00324c74(((void *) value) + 0x70);
    }
    gen_callee_00324c44(((void *) value) + 0x44);
  }

  gen_callee_0033057c(handle);
  return offset2;
}
