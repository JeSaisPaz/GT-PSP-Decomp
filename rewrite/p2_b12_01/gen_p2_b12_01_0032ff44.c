/* GT PSP EBOOT 0x0032ff44 - leaf helper */
#include "p2_b12_01.h"
s32 gen_p2_b12_01_0032ff44(u32 value, u32 value2, s32 value3, s32 value4, u32 value5, u32 value6, s32 *object7)
{
  s32 state;
  s32 status;
  s32 mode;
  s32 word;
  s64 flag;
  s32 result;
  (void) value2;
  word = 0;
  state = FUN_0032fc0c(value, 1, 0);
  if (state < 0)
    goto label_1;
  if ((value3 != 0) || (value4 != 0))
  {
    flag = FUN_0032fb30(state, (s64) ((((u64) value4) << 32) | ((u32) value3)), 0);
    if (flag < 0)
    {
      FUN_0032fa24(state);
      state = (s32) flag;
      goto label_1;
    }
    if (flag != ((((u64) value4) << 32) | ((u32) value3)))
    {
      FUN_0032fa24(state);
      word = 0;
      state = -0x7ffdfcdc;
      goto label_1;
    }
  }
  status = FUN_0032fd3c(state, value5, value6);
  mode = status;
  word = 0;
  if ((-1) < status)
  {
    mode = 0;
    word = status;
  }
  result = FUN_e041_0032fa24(state);
  state = mode;
  if (mode == 0)
  {
    state = result;
  }
  label_1:
  if (object7 != 0)
  {
    *object7 = state;
  }

  return word;
}
