/* GT PSP EBOOT 0x00105348 - leaf helper */
#include "p2r7_b04_00.h"
float p2r7_p2r7_b04_00_00105348(Arg0Object_999e06 *value, Arg1Object_c76783 *object2)
{
  s32 offset;
  void *cursor;
  s32 delta;
  float value_f;
  if ((((object2->f32_0 < value->f32_28) || (object2->f32_4 < value->f32_2c)) || (object2->f32_8 < value->f32_30)) || (((value->f32_34 < object2->f32_0) || (value->f32_38 < object2->f32_4)) || ((value->f32_3c < object2->f32_8) || (value->u16_2 == 0))))
  {
    label_1:
    value_f = -1.0f;

  }
  else
  {
    delta = 0;
    cursor = GT_LOAD_P(void, value->voidptr_20);
    while (1)
    {
      offset = delta * 4;
      delta = delta + 1;
      value_f = (float) FUN_00105184(*((u32 *) (offset + cursor)), object2, value->u32_1c);
      if (0.0f <= value_f)
        break;
      if (((s32) ((u32) value->u16_2)) <= delta)
        goto label_1;
      cursor = GT_LOAD_P(void, value->voidptr_20);
    }

  }
  return value_f;
}
