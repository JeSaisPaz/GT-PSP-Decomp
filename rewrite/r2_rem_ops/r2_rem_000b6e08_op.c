/* GT PSP EBOOT 0x000b6e08 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b6e08_op(GenObj_rem_arg0_2e5aca *object, GenObj_rem_arg1_6737f3 *object2, GenObj_rem_arg2_47f0c5 *value3, s32 value4)
{
  const u8 *input = (const u8 *) object2;
  u8 state;
  u8 *cursor;
  float fvalue;
  s32 i;
  float *out;

  object->f_14 = ((float) ((u32) input[3] * 5)) * 0.01f;
  object->f_24 = (float) input[7];
  object->f_28 = (float) input[8];
  state = input[6];
  object->f_40 = 1.0f;
  object->f_20 = 1.0f / (((float) ((u32) state << 1)) * 0.2777778f);
  object->f_94 = input[0x1e];
  if (value4 == 3)
  {
    object->f_94 = 1;
  }
  object->f_95 = input[0x2a];
  out = &object->f_88;
  for (i = 0; i < 3; i++)
  {
    state = input[0x27 + i];
    if (state == 0)
    {
      state = gen_arru8_00485dc0[i];
    }
    out[i] = (float) state;
  }
  state = input[0];
  object->f_4 = 1.0f;
  fvalue = 80.0f;
  object->f_0 = ((float) state) * 0.01f;
  state = input[1];
  object->f_c = 1.0f;
  object->f_8 = ((float) state) * 0.01f;
  object->f_10 = ((float) ((s32) (input[2] - 100))) * 0.2777778f;
  object->f_18 = ((float) input[4]) * 0.01f;
  object->f_1c = ((float) input[5]) * 0.01f;
  object->f_2c = ((float) input[0xe]) * 0.01f;
  object->f_30 = ((float) input[0xf]) * 0.2777778f;
  object->f_34 = ((float) ((u32) input[0x10] * 10)) * 0.017453292f;
  object->f_3c = (u32) input[0x11] * 10;
  if (input[0x12] != 0)
  {
    fvalue = (float) input[0x12];
  }
  object->f_38 = fvalue * 0.2777778f;
  fvalue = value3->f_fc;
  object->f_4c = 0;
  object->f_50 = 0.0f;
  object->f_0 = object->f_0 * fvalue;
  object->f_54 = 0.0f;
  if ((input[0x1d] != 0) && (input[0x1c] != 0))
  {
    object->f_4c = 1;
    object->f_50 = ((float) input[0x1c]) * 0.017453292f;
    object->f_54 = ((float) input[0x1d]) * 0.2777778f;
  }
  cursor = gen_callee_000b661c();
  state = cursor[value4 + 0x20];
  if ((state != 0) && (state != 100))
  {
    object->f_54 = object->f_54 * (((float) state) / 100.0f);
  }
  out = &object->f_7c;
  for (i = 0; i < 3; i++)
  {
    out[i] = 1.0f;
    if ((input[0x1b] == 0x20) && ((state = input[0x20 + i], state != 0) && (state != 100)))
    {
      out[i] = ((float) state) / 100.0f;
    }
  }
  object->f_99 = 0;
  object->f_96 = 0;
  object->f_97 = 0;
  object->f_98 = 0;
  return;
}
