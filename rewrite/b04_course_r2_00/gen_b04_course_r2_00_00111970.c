/* GT PSP EBOOT 0x00111970 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00111970(u32 value, s32 value2, u32 value3, float *object4, float *object5)
{
  s32 offset;
  LocalView_b04_course_r2_00_00111970_tmp2 *object_ptr;
  s32 word;
  u32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = FUN_00151300(value, value3);
  *object4 = 0.0f;
  *object5 = 1.0f;
  state = (u32) object_ptr->u8_e9;
  if (((1 << (state & 0x1f)) & (*((u32 *) (((u8 *) gen_arru32_004d993c) + (value2 * 4))))) == 0)
  {
    return;
  }
  if (value2 == 1)
  {
    FUN_00137160(value, value3, object4, object5);
    return;
  }
  if (((value2 == 4) || (value2 == 6)) || (value2 == 7))
  {
    FUN_00137cdc(object_ptr, object4, object5);
    return;
  }
  if (((u8) object_ptr->s8_10c) == '\0')
  {
    *object4 = 0.0f;
    label_1:
    *object5 = 1.0f;

  }
  else
  {
    word = 0;
    if (state < 0x17)
    {
      state = 1 << (state & 0x1f);
      if ((state & 0x200c02) != 0)
      {
        *object4 = 0.0f;
        goto label_1;
      }
      word = 2;
      if (((state & 0x500040) == 0) && ((word = 1, (state & 0x603c) == 0)))
      {
        word = 0;
      }
    }
    offset = word * 0x84;
    value_f = (float) FUN_001427ac(gt_fpu_from_bits(object_ptr->u32_104), gen_arru8_004ede60 + offset);
    scale_f = (float) FUN_001427ac(gt_fpu_from_bits(object_ptr->u32_100), gen_arru8_004edeac + offset);
    scale_f = (float) FUN_00345d7c(GenAddF(GenMulF(scale_f, scale_f), GenMulF(value_f, value_f)));
    value_f = GenSubF(object_ptr->f32_4c, ((float *) (void *) gen_arru8_004edebc)[word * 0x21]);
    if (0.0f < value_f)
    {
      scale_f = GenAddF(scale_f, GenMulF(value_f, ((float *) (void *) gen_arru8_004edec0)[word * 0x21]));
    }
    if (scale_f == 0.0f)
    {
      *object4 = scale_f;
    }
    else
    {
      *object4 = GenAddF(scale_f, ((float *) (void *) gen_arru8_004edeb8)[word * 0x21]);
    }
    value_f = (float) FUN_001427ac(gt_fpu_from_bits(object_ptr->u32_104), gen_arru8_004edc50 + offset);
    scale_f = (float) FUN_001427ac(gt_fpu_from_bits(object_ptr->u32_100), gen_arru8_004edc9c + offset);
    ratio_f = ((float *) (void *) gen_arru8_004edca8)[word * 0x21];
    value_f = (float) FUN_00345d7c(GenAddF(GenMulF(scale_f, scale_f), GenMulF(value_f, value_f)));
    scale_f = GenSubF(object_ptr->f32_4c, ((float *) (void *) gen_arru8_004edcac)[word * 0x21]);
    ratio_f = GenAddF(ratio_f, value_f);
    if (0.0f < scale_f)
    {
      ratio_f = GenAddF(ratio_f, GenMulF(scale_f, ((float *) (void *) gen_arru8_004edcb0)[word * 0x21]));
    }
    *object5 = ratio_f;
  }
  return;
}
