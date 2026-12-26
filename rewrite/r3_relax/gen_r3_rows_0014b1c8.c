/* GT PSP EBOOT 0x0014b1c8 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0014b1c8(GenObj_r3_rows_arg0_9b02b2 *object, GenObj_r3_rows_arg1_8b724c *object2, u32 value3)
{
  u8 word;
  u8 word2;
  u8 word3;
  s32 state;
  u8 word4;
  u32 word5;
  float fvalue;
  u8 word6;
  u8 word7;
  word = object2->f_8;
  word2 = object2->f_5;
  word5 = (u32) word2;
  object->f_0 = gt_fpu_mul((float) word, 0.01f);
  object->f_4 = gt_fpu_mul((float) object2->f_9, 0.01f);
  word3 = object2->f_a;
  object->f_c_u8 = word2 & 1;
  object->f_d = (s8) ((word5 & 3) >> 1);
  object->f_e = (s8) ((word5 & 7) >> 2);
  object->f_f = (s8) ((word5 & 0xf) >> 3);
  object->f_8 = gt_fpu_mul((float) word3, 0.01f);
  if (((object->f_c_u32 & 0xffff) == 0) || ((word4 = 1, gt_fpu_mul((float) word, 0.01f) == 0.0f)))
  {
    word4 = 0;
  }
  object->f_30 = word4;
  if (((object->f_c_u32 & 0xffff0000) == 0) || ((word4 = 1, object->f_8 == 0.0f)))
  {
    word4 = 0;
  }
  object->f_31 = word4;
  word6 = object2->f_c;
  object->f_10 = gt_fpu_mul((float) word6, 0.01f);
  object->f_14 = gt_fpu_mul((float) object2->f_d, 0.01f);
  word7 = object2->f_e;
  object->f_1c_s8 = (s8) ((word5 & 0x1f) >> 4);
  object->f_1d = (s8) ((word5 & 0x3f) >> 5);
  object->f_1e = (s8) ((word5 & 0x7f) >> 6);
  object->f_1f = word2 >> 7;
  object->f_18 = gt_fpu_mul((float) word7, 0.01f);
  if (((object->f_1c_u32 & 0xffff) == 0) || ((word4 = 1, gt_fpu_mul((float) word6, 0.01f) == 0.0f)))
  {
    word4 = 0;
  }
  object->f_32 = word4;
  if (((object->f_1c_u32 & 0xffff0000) == 0) || ((word4 = 1, object->f_18 == 0.0f)))
  {
    word4 = 0;
  }
  object->f_33 = word4;
  object->f_24 = gt_fpu_mul((float) object2->f_0, 0.1f);
  object->f_28 = gt_fpu_mul((float) object2->f_1, 0.01f);
  object->f_20 = gt_fpu_mul((float) object2->f_2, 0.1f);
  object->f_2c = gt_fpu_mul((float) object2->f_3, 0.01f);
  state = gen_callee_00141628();
  if ((state != 0) && ((value3 & 0xFFu) == 0u))
  {
    if (object2->f_0 == 0)
    {
      object->f_24 = 0.0f;
    }
    else
    {
      fvalue = (float) gen_callee_0014b130((u32) object2->f_0);
      object->f_24 = fvalue;
    }
    object->f_28 = gt_fpu_mul((float) object2->f_1, 0.2777778f);
  }
  return;
}

