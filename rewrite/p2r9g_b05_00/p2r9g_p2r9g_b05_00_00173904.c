/* GT PSP EBOOT 0x00173904 - leaf helper */
#include "p2r9g_b05_00.h"
#include "../include/gt_div.h"
s32 p2r9g_p2r9g_b05_00_00173904(Arg0Object_1c5816 *value, s32 value2, Arg2Object_027833 *value3, s32 value4)
{
  s16 word;
  s16 data_word;
  u32 offset;
  u32 result;
  s32 delta;
  s32 field_value;
  float value_f;
  float scale_f;
  LocalView_p2r9g_b05_00_00173904_tmp5 *object_ptr;
  float ratio_f;
  s32 state;
  result = 2;
  if (value3 != 0)
  {
    result = 0;
  }
  value_f = (float) FUN_001731f4(value, value2, result);
  result = 3;
  if (value3 != 0)
  {
    result = 1;
  }
  scale_f = (float) FUN_001731f4(value, value2, result);
  ratio_f = GenSqrtF(GenAddF(GenMulF(value_f, value_f), GenMulF(scale_f, scale_f)));
  if (0.0f < ratio_f)
  {
    value_f = GenDivF(value_f, ratio_f);
    scale_f = GenDivF(scale_f, ratio_f);
  }
  value_f = (float) FUN_00362fbc(scale_f, value_f);
  scale_f = (float) gt_sdiv(8, value4);
  state = gt_fpu_trunc_w(GenDivF(GenAddF(GenAddF(GenDivF(GenMulF(value_f, 180.0f), 3.1415927f), 180.0f), GenMulF(scale_f, 22.5f)), GenMulF(scale_f, 45.0f)));
  field_value = 0;
  if (value4 != state)
  {
    field_value = gt_sdiv(8, value4) * state;
  }
  delta = value2 * 2;
  object_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) (((void *) value3) + delta))) * 4);
  value_f = object_ptr->f32_14c;
  object_ptr->f32_14c = ratio_f;
  if (0.5f < ratio_f)
  {
    if (value_f < 0.5f)
    {
      FUN_00173390(value, value2);
      *((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) (((void *) value) + delta))) + ((u32) ((__UINTPTR_TYPE__) value3)))) + 0x14a))) = 1;
    }
    else
    {
      value3 = (Arg2Object_027833 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) (((void *) value) + delta)) + (u32) (__UINTPTR_TYPE__) value3)));
      offset = (u32) value3->u8_14a;
      if (offset != 0)
      {
        word = value->s16_174;
        data_word = value->s16_176;
        if (offset != ((u32) ((s32) word)))
        {
          field_value = -1;
        }
        value3->s8_14a = (s8) (offset + 1);
        if ((((s32) word) + ((s32) data_word)) <= ((s32) ((offset + 1) & 0xff)))
        {
          value3->s8_14a = (s8) word;
        }
      }
    }
  }
  else
  {
    *((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) (((void *) value) + delta))) + ((u32) ((__UINTPTR_TYPE__) value3)))) + 0x14a))) = 0;
    field_value = -1;
  }
  return field_value;
}
