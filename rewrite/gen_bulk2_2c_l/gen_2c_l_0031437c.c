/* GT PSP EBOOT 0x0031437c - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_7819e6 *gen_2c_l_0031437c(GenObj_2c_l_arg0_7819e6 *object, u32 value2)
{
  GenFrame_0031437c frame;
  u8 word;
  s32 state;
  s32 state2;
  u32 result;
  u32 word2;
  u32 word3;
  gen_callee_00308e58(object);
  state = gen_callee_00476848(value2, frame.f_100);
  word3 = frame.f_f8;
  if (state == 0)
  {
    word2 = 3;
    result = 0;
    if (((frame.f_100[0] & 0xf000) != 0x1000) && ((0 < frame.f_f4) || ((word2 = 1, (frame.f_f4 == 0) && (8 < frame.f_f8)))))
    {
      state = gen_callee_0032fc0c(value2, 1, 0);
      if ((-1) < state)
      {
        state2 = gen_callee_0032fd3c(state, &frame.f_80, 8);
        if (state2 == 8)
        {
          if ((frame.f_80 == (-0x8113b)) || (frame.f_80 == (-0x10224bb)))
          {
            word3 = -frame.f_7c;
            word = 1;
          }
          else
          {
            word = 0;
          }
        }
        else
        {
          word = 0;
        }
        gen_callee_0032fa24(state);
        if (word)
        {
          word2 = 2;
          result = 1;
          goto label_1;
        }
      }
      word2 = 1;
      result = 0;
    }
  }
  else
  {
    word2 = 0;
    result = 0;
    if (state < 0)
    {
      result = gen_callee_0031430c(state);
      object->f_0 = result;
      return object;
    }
  }
  label_1:
  object->f_4 = word2;

  object->f_8 = result;
  object->f_10 = word3;
  object->f_14 = 0;
  object->f_18 = frame.f_f8;
  object->f_1c = frame.f_f4;
  object->f_0 = 0;
  return object;
}
