/* GT PSP EBOOT 0x002cf43c - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cf43c(GenObj_2c_a_arg0_f56df3 *object, void *value2)
{
  s32 state;
  void *cursor;
  s32 offset;
  s32 state2;
  s32 offset2;
  state2 = object->f_4;
  if (0 < state2)
  {
    cursor = GT_LOAD_P(void, object->f_0);
    offset = 0;
    do
    {
      offset2 = offset * 0x20;
      offset = offset + 1;
      state = gen_callee2_00331fd8(cursor + 0x10, value2);
      if (state == 0)
      {
        gen_callee_002b53b4(cursor);
        *((u8 *) ((offset2 + GT_LOAD_P(void, object->f_0)) + 0x10)) = 0;
        return 1;
      }
      cursor = cursor + 0x20;
    }
    while (offset != state2);
  }
  return 0;
}
