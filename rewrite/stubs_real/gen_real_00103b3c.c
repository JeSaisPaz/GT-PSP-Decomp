/* GT PSP EBOOT 0x00103b3c - leaf helper */
#include "stubs_real.h"
s32 gen_real_00103b3c(float fvalue, Arg1Object_8a7942 *value2)
{
  s32 word;
  s32 state;
  s32 offset;
  s32 delta;
  word = -1;
  if (!((fvalue) < (GT_LOAD_P(LocalView_real_NestedView_00103b3c_1, value2->ptr_24)->f32_4)))
  {
    state = value2->s32_20;
    delta = 0;
    if (0 < state)
    {
      word = state;
      while (1)
      {
        offset = state >> 1;
        if (!((fvalue) < ((*((float *) ((((u8 *) GT_LOAD_P(LocalView_real_NestedView_00103b3c_1, value2->ptr_24)) + ((offset * 0x7c))) + 0x4))))))
        {
          delta = offset + 1;
          offset = word;
        }
        if (offset <= delta)
          break;
        state = offset + delta;
        word = offset;
      }

      word = delta + (-1);
    }
  }
  return word;
}
