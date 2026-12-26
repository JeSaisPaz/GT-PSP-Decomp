/* GT PSP EBOOT 0x0015a6a8 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015a6a8(GenObj_r3_rows_arg0_b98f41 *object, GenObj_r3_rows_arg1_cb5fc9 *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u8 state;
  u32 word;
  gen_callee_0015a63c(object);
  if (value3 != '\0')
  {
    if (gen_u8_004ef5ee == '\0')
    {
      state = object2->f_0;
    }
    else
    {
      object->f_30 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6fe), 0.001f);
      object->f_34 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6fc), 0.001f);
      object->f_38 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6fa), 0.001f);
      object->f_3c = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6f8), 0.001f);
      object->f_40 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6f6), 0.001f);
      object->f_44 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6f4), 0.001f);
      object->f_48 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6f2), 0.001f);
      object->f_4c = gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da6f0), 0.001f), 0.000102040816f);
      object->f_50 = gt_fpu_mul((float) gen_f32_004da6ef, -0.01f);
      object->f_54 = gt_fpu_mul((float) gen_f32_004da6ee, 0.01f);
      object->f_58 = gt_fpu_mul((float) gen_f32_004da6ed, 0.01f);
      word = (u32) gen_data_004ef5ed;
      object->f_60 = 1.0f;
      object->f_5c = gt_fpu_mul((float) word, 0.01f);
      word = (u32) gen_data_004da6ec;
      object->f_69_u8 = 1;
      object->f_64 = gt_fpu_mul((float) word, 0.01f);
      state = object2->f_0;
    }
    if ((state != 0) && (object2->f_7 < state))
    {
      if ((object2->f_8 < object2->f_1) && (((object2->f_5 < object2->f_7) && (object2->f_6 < object2->f_8)) && (object2->f_2 < object2->f_1)))
      {
        object->f_18 = gt_fpu_mul((float) state, 10000.0f);
        object->f_1c = gt_fpu_mul((float) object2->f_1, 0.01f);
        object->f_20 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) (100 - ((u32) object2->f_2))), 0.01f);
        if (object->f_69 == '\0')
        {
          object->f_0 = gt_fpu_mul((float) object2->f_3, -10000.0f);
          object->f_4 = gt_fpu_mul((float) object2->f_4, 0.01f);
        }
        else
        {
          object->f_0 = 0.0f;
          object->f_4 = 0.0f;
        }
        object->f_8 = gt_fpu_mul((float) object2->f_5, 10000.0f);
        object->f_c = gt_fpu_mul((float) object2->f_6, 0.01f);
        object->f_10 = gt_fpu_mul((float) object2->f_7, 10000.0f);
        object->f_14 = gt_fpu_mul((float) object2->f_8, 0.01f);
        object->f_24 = gt_fpu_div((float) gen_f32_004da612, 100.0f);
        object->f_28 = gt_fpu_div((float) gen_f32_004da616, 100.0f);
        word = (u32) gen_data_004da617;
        object->f_68 = 1;
        object->f_2c = gt_fpu_div((float) word, -100.0f);
      }
    }
  }
  return;
}


