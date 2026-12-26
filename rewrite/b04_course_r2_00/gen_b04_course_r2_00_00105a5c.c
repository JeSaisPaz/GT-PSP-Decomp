/* GT PSP EBOOT 0x00105a5c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105a5c(float fvalue, float fvalue2, float fvalue3, Arg3Object_4198d7 *object4)
{
  s32 word;
  s32 *aux_ptr;
  s32 state;
  state = object4->s32_0;
  if (state == 0)
  {
    return;
  }
  word = 0;
  if (((float) object4->f32_4) == fvalue)
  {
    if (fvalue2 != ((float) object4->f32_8))
    {
      object4->f32_4 = fvalue;
      goto label_1;
    }
    if (fvalue3 == ((float) object4->f32_c))
    {
      return;
    }
  }
  object4->f32_4 = fvalue;
  label_1:
  object4->f32_8 = fvalue2;

  object4->f32_c = fvalue3;
  if (state != 0)
  {
    aux_ptr = FUN_00105b60(state, fvalue, fvalue2, fvalue3);
    word = *aux_ptr;
  }
  object4->s32_10 = word;
  return;
}
