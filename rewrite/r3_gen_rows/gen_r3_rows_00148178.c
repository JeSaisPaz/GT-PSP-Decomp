/* GT PSP EBOOT 0x00148178 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_00148178(void *value, u32 value2_word, u32 value3_word, GenObj_r3_rows_arg3_0e669a *object4)
{
  s16 value2 = (s16) value2_word;
  u16 value3 = (u16) value3_word;
  GenFrame_00148178 frame;
  float *handle;
  u8 *cursor;
  s32 offset;
  s32 state;
  s16 *cursor2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  cursor2 = frame.f_40;
  fvalue3 = 0.0f;
  fvalue2 = 0.0f;
  frame.f_40[0] = value2;
  frame.f_40[1] = value3;
  object4->f_0 = 0.0f;
  object4->f_4 = 0.0f;
  cursor = value;
  offset = 0;
  do
  {
    handle = (void *) (cursor + 0xe4);
    state = offset + 1;
    cursor = cursor + 4;
    if ((*handle) != fvalue2)
    {
      fvalue = (float) gen_callee_0014807c(value, (s32) (*cursor2), offset);
      fvalue3 = gt_fpu_add(fvalue3, fvalue);
      object4->f_0 = fvalue;
    }
    cursor2 = cursor2 + 1;
    object4 = (void *) (&object4->f_4);
    offset = state;
  }
  while (state != 2);
  return gt_fpu_add(fvalue3, 1.0f);
}

