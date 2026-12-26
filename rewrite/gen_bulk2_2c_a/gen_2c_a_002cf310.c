/* GT PSP EBOOT 0x002cf310 - leaf helper */
#include "gen_bulk2_2c_a.h"

s32 gen_2c_a_002cf310(GenObj_2c_a_arg0_31e67e *object, void *value2)
{
  s32 state;
  s32 offset;
  s32 offset2;
  s32 state2;
  state2 = object->f_4;
  if (0 < state2)
  {
    offset = object->f_0;
    offset2 = 0;
    do
    {
      offset2 = offset2 + 1;
      state = gen_callee_00331fd8(offset + 0x10, value2);
      if (state == 0)
      {
        return offset;
      }
      offset = offset + 0x20;
    }
    while (offset2 != state2);
  }
  return 0;
}
