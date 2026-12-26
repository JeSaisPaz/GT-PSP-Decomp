/* GT PSP EBOOT 0x00126e14 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00126e14(u32 value, Arg1Object_cd63f9 *object2, Arg2Object_94a1b3 *value3, u32 value4, s32 value5, u32 value6_word)
{
  u8 value6 = (u8) value6_word;
  u8 word;
  float value_f;
  switch (value4)
  {
    case 3:
      value5 = -value5;

    case 1:

    case 2:
      FUN_00126980(value3, value5, object2->u32_0);
      return;

    case 4:
      FUN_001269e4(value3, value5, object2->u32_4);
      return;

    case 5:
      FUN_00126a38(value3, value5);
      return;

    case 6:
      FUN_00126a78(value3, value5, (value & 3) >> 1);
      return;

    case 7:
      FUN_00126acc(value3, value5);
      return;

    case 8:
      FUN_00126b0c(value3, value5);
      return;

    case 9:
      word = value5 != 0;
      if (value6 == '\0')
    {
      word = 0x3fff < value5;
    }
      if (!word)
    {
      return;
    }
      value3->s8_2 = value3->s8_2 + '\x01';
      break;

    case 10:
      word = value5 != 0;
      if (value6 == '\0')
    {
      word = 0x3fff < value5;
    }
      if (!word)
    {
      return;
    }
      value3->s8_2 = value3->s8_2 + (-1);
      break;

    case 0xb:
      if ((value & 4) == 0)
    {
      return;
    }
      FUN_00126b4c(value3, value5);
      if ((value & 8) != 0)
    {
      return;
    }
      value3->u8_14 = value3->u8_14 | 4;
      break;

    case 0xc:
      if ((value & 4) == 0)
    {
      return;
    }
      FUN_00126b60(value3, value5);
      return;

    case 0xd:
      if ((value & 4) == 0)
    {
      return;
    }
      FUN_00126b6c(value3, value5);
      return;

    case 0xe:
      word = value5 != 0;
      if (value6 == '\0')
    {
      word = 0x3fff < value5;
    }
      if (!word)
    {
      return;
    }
      value3->u8_7 = value3->u8_7 | 2;
      break;

    case 0xf:
      word = value5 != 0;
      if (value6 == '\0')
    {
      word = 0x3fff < value5;
    }
      if (!word)
    {
      return;
    }
      value3->u8_7 = value3->u8_7 | 4;
      break;

    case 0x10:
      value_f = GenMulF((float) (value5 + (-0x4000)), 6.1035156e-05f);
      if (GenAbsF(value_f) <= GenAbsF(value3->f32_2c))
    {
      return;
    }
      value3->f32_2c = value_f;
      break;

    case 0x11:
      value5 = -value5;

    case 0x12:
      if (GenAbsF(GenDivF(gt_fpu_cvt_s_w(value5), 32767.0f)) <= GenAbsF(value3->f32_2c))
    {
      return;
    }
      value3->f32_2c = GenDivF(gt_fpu_cvt_s_w(value5), 32767.0f);
      break;

    case 0x13:
      value3->s32_34 = value5;

  }

  return;
}
