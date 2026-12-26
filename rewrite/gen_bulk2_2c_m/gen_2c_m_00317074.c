/* GT PSP EBOOT 0x00317074 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317074(GenObj_2c_m_arg0_888834 *value, u32 value2, u32 value3, s32 value4)
{
  u32 state;
  u32 offset;
  u64 result;
  (void) value2;
  if ((value->f_28 != 0) || (value->f_2c != 0))
  {
    result = gen_callee_00317000(value);
    state = value3 - ((s32) result);
    offset = value4 - ((s32) (((u64) result) >> 0x20));
    if ((0 < ((s32) (offset - (value3 < state)))) || ((offset == (value3 < state)) && (state != 0)))
    {
      gen_callee_0032a2b8(state);
      return;
    }
  }
  return;
}
