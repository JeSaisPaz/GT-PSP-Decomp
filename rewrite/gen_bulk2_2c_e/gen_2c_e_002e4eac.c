/* GT PSP EBOOT 0x002e4eac - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e4eac(GenObj_2c_e_arg0_03b2e7 *value)
{
  GenFrame_002e4eac frame;
  s16 state;
  u32 result;
  u32 result2;
  s8 state2;
  s16 *cursor;
  s32 offset;
  offset = 0;
  state2 = ((u8) value->f_36);
  frame.f_20[0] = 0;
  if ('\0' < state2)
  {
    cursor = &value->f_38;
    state = *cursor;
    while (1)
    {
      offset = offset + 1;
      cursor = cursor + 1;
      if ((-1) < state)
      {
        result = gen_callee_002e5eb8((s32) state);
        state2 = ((u8) value->f_36);
        frame.f_20[0] = frame.f_20[0] | result;
      }
      if (state2 <= offset)
        break;
      state = *cursor;
    }

  }
  if ((frame.f_20[0] & 2) != 0)
  {
    frame.f_20[0] = frame.f_20[0] | 0x40;
  }
  if ((('\0' < state2) && ((-1) < value->f_38)) && (value->f_28 != 0))
  {
    result2 = (u32) gen_callee_002e5efc(value->f_38);
    result2 = gen_callee_002ddd6c(GT_LOAD_P(GenObj_2c_e_GenObjNest_002e4eac_2, GT_LOAD_P(GenObj_2c_e_GenObjNest_002e4eac_1, value->f_10)->f_10)->f_8, value->f_54, value->f_58, value->f_2c, value->f_30, value->f_3c, result2, frame.f_20);
    value->f_3c = result2;
  }
  return frame.f_20[0];
}
