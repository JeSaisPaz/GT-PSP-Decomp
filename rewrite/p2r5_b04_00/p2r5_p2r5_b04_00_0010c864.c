/* GT PSP EBOOT 0x0010c864 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0010c864(Arg0Object_d7f5cf *value)
{
  void *cursor;
  u8 word;
  LocalView_p2r5_b04_00_0010c864_fval *object_ptr;
  s32 offset;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  if ('\0' < value->s8_44)
  {
    offset = 0;
    cursor = GT_LOAD_P(void, value->voidptr_40);
    while (1)
    {
      word = value->u8_46;
      object_ptr = cursor + (offset * 0x10);
      delta_f = object_ptr->f32_0;
      offset = offset + 1;
      weight_f = object_ptr->f32_4;
      factor_f = object_ptr->f32_10;
      ratio_f = object_ptr->f32_14;
      if ((word & 1) != 0)
      {
        delta_f = (float) FUN_003807a8(delta_f);
        delta_f = GenMulF(delta_f, 0.30103f);
        factor_f = (float) FUN_003807a8(factor_f);
        factor_f = GenMulF(factor_f, 0.30103f);
        word = value->u8_46;
      }
      if ((word & 2) != 0)
      {
        weight_f = (float) FUN_003807a8(weight_f);
        weight_f = GenMulF(weight_f, 0.30103f);
        ratio_f = (float) FUN_003807a8(ratio_f);
        ratio_f = GenMulF(ratio_f, 0.30103f);
      }
      factor_f = GenSubF(factor_f, delta_f);
      value_f = 0.0f;
      scale_f = -0.0f;
      if (0.0f < factor_f)
      {
        if (factor_f < 1.1754944e-38f)
        {
          factor_f = 1.1754944e-38f;
        }
        value_f = GenDivF(GenSubF(ratio_f, weight_f), factor_f);
        scale_f = GenNegF(value_f);
      }
      object_ptr->f32_8 = value_f;
      object_ptr->f32_c = GenAddF(weight_f, GenMulF(delta_f, scale_f));
      if (value->s8_44 <= offset)
        break;
      cursor = GT_LOAD_P(void, value->voidptr_40);
    }

  }
  return;
}
