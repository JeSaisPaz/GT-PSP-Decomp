/* GT PSP EBOOT 0x00103d6c - leaf helper */
#include "stubs_real.h"
s32 gen_real_00103d6c(float fvalue, Arg1Object_d245ed *value2, u32 value3)
{
  s32 offset;
  s32 delta;
  s32 state;
  s32 distance;
  s32 word;
  void *cursor;
  offset = FUN_00103d64();
  cursor = (void *) GT_LOAD_P(void, value2->voidptr_30);
  delta = -1;
  if (!((fvalue) < ((*((float *) (((offset * 0x30) + cursor) + 0x10))))))
  {
    state = FUN_00103d5c(value2, value3);
    delta = -1;
    if (0 < state)
    {
      delta = 0;
      word = state;
      do
      {
        distance = state >> 1;
        if (!((fvalue) < ((*((float *) ((((offset + distance) * 0x30) + cursor) + 0x10))))))
        {
          delta = distance + 1;
          distance = word;
        }
        state = distance + delta;
        word = distance;
      }
      while (delta < distance);
      delta = delta + (-1);
    }
  }
  return delta;
}
