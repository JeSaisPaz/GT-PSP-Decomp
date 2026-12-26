/* GT PSP EBOOT 0x0017ebe8 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017ebe8(Arg0Object_72b42b *value, Arg1Object_2fbac3 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  u8 word;
  u32 result;
  u32 data_word;
  u32 call_result;
  float value_f;
  u32 out_value;
  if (GT_LOAD_P(void, value->voidptr_1f0) != 0)
  {
    GT_LOAD_FN(Vcall_0017ebe8_1, GT_LOAD_P(Vtable_0017ebe8_obj1, ((LocalView_p2r2_b05_00_0017ebe8_obj1 *) GT_LOAD_P(void, value->voidptr_1f0))->ptr_0)->ptr_8)(((LocalView_p2r2_b05_00_0017ebe8_obj1 *) GT_LOAD_P(void, value->voidptr_1f0)), value2, value3, value4, gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    return;
  }
  value_f = GenSubF(value->f32_218, value->f32_230);
  if (((value->s8_206 < '\x04') || (value_f <= (-0.1f))) || (0.1f <= value_f))
    goto label_1;
  data_word = value2->u32_70;
  call_result = value2->u32_14;
  if ((data_word & 1) == 0)
  {
    label_2:
    word = 0;

  }
  else
  {
    result = FUN_35d9_00173270(call_result, 0);
    word = 1;
    if ((result & 0x400) == 0)
      goto label_2;
  }
  if ((((data_word & 2) != 0) && ((out_value = FUN_35d9_00173270(call_result, 1), (out_value & 0x400) != 0))) || word)
  {
    return;
  }
  label_1:
  FUN_0017eba4(value, value2, value3, value4);

  return;
}
