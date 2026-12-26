/* GT PSP EBOOT 0x002db670 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002db670(float fvalue, GenObj_2c_c_arg1_ef0746 *value2, s32 value3)
{
  u8 word;
  s32 state;
  s32 state2;
  if (0.0f < fvalue)
  {
    gen_callee_002dceb0(value2, 0, 1, fvalue);
    return;
  }
  if ((-1) < value2->f_22)
  {
    gen_callee_002d6fac((s32) value2->f_22, 0, 0xffffffff, 0xffffffff, 0);
  }
  state = gen_callee_002d57cc();
  if (state == 0)
  {
    state = gen_callee_002e7954();
    state2 = gen_callee_002d5798();
    if ((state == state2) && (value2->f_22 < 0))
    {
      gen_callee_002da0e4(value2, value3);
      return;
    }
  }
  if (value3 != 0)
  {
    if ((value2->f_8b & 0x10) != 0)
    {
      word = value2->f_8b;
      goto label_1;
    }
    gen_callee_002e7808();
    value2->f_8a = value2->f_8a | 0x10;
    value2->f_8b = value2->f_8b | 0x10;
    gen_callee_002e782c();
  }
  word = value2->f_8b;
  label_1:
  if ((word & 2) == 0)
  {
    gen_callee_002e7808();
    value2->f_8a = value2->f_8a | 2;
    value2->f_8b = value2->f_8b | 2;
    gen_callee_002e782c();
  }

  return;
}
