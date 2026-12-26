/* GT PSP EBOOT 0x000c01ac - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c01ac_op(GenObj_rem_arg0_e5d305 *value, GenObj_rem_arg1_36de21 *value2, s32 value3, u32 value4_word, GenObj_rem_arg4_0e0535 *value5)
{
  u8 value4 = (u8) value4_word;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  float fvalue13;
  float fvalue14;
  float fvalue15;
  float fvalue16;
  float fvalue17;
  float fvalue18;
  float fvalue19;
  float fvalue20;
  fvalue2 = value2->f_2c - value->f_2c;
  if (5.0f < GenAbsF(fvalue2))
  {
    return;
  }
  fvalue15 = value2->f_30;
  if (value4 == '\0')
  {
    fvalue12 = value->f_28;
    fvalue16 = value->f_30;
    if (((((value2->f_28 - fvalue12) * value->f_40) + (fvalue2 * value->f_44)) + ((fvalue15 - fvalue16) * value->f_48)) <= 0.0f)
    {
      return;
    }
  }
  else
  {
    fvalue12 = value->f_28;
    fvalue16 = value->f_30;
  }
  for (offset = 2; offset != (-1); offset = offset + (-1))
  {
  }

  fvalue8 = value->f_4c * value->f_34;
  fvalue7 = value->f_40 * (-value->f_60);
  fvalue3 = value->f_54 * value->f_40;
  fvalue10 = fvalue8 + fvalue7;
  fvalue8 = fvalue8 + fvalue3;
  fvalue9 = value->f_3c * (-value->f_58);
  fvalue2 = value->f_34 * (-value->f_58);
  fvalue6 = value->f_54 * value->f_48;
  fvalue5 = value->f_4c * value->f_3c;
  fvalue = value->f_48 * (-value->f_60);
  fvalue13 = fvalue6 + fvalue9;
  fvalue17 = fvalue3 + fvalue2;
  fvalue4 = fvalue5 + fvalue;
  fvalue7 = fvalue7 + fvalue2;
  fvalue = fvalue + fvalue9;
  fvalue5 = fvalue5 + fvalue6;
  fvalue2 = fvalue10;
  if (fvalue10 <= fvalue8)
  {
    fvalue2 = fvalue8;
  }
  fvalue6 = fvalue17;
  if (fvalue17 <= fvalue7)
  {
    fvalue6 = fvalue7;
  }
  if (fvalue6 <= fvalue2)
  {
    fvalue6 = fvalue2;
  }
  fvalue6 = fvalue6 + fvalue12;
  fvalue2 = fvalue4;
  if (fvalue4 <= fvalue5)
  {
    fvalue2 = fvalue5;
  }
  fvalue9 = fvalue13;
  if (fvalue13 <= fvalue)
  {
    fvalue9 = fvalue;
  }
  if (fvalue9 <= fvalue2)
  {
    fvalue9 = fvalue2;
  }
  fvalue9 = fvalue9 + fvalue16;
  if (fvalue10 <= fvalue8)
  {
    fvalue8 = fvalue10;
  }
  if (fvalue17 <= fvalue7)
  {
    fvalue7 = fvalue17;
  }
  if (fvalue7 <= fvalue8)
  {
    fvalue8 = fvalue7;
  }
  fvalue8 = fvalue8 + fvalue12;
  if (fvalue4 <= fvalue5)
  {
    fvalue5 = fvalue4;
  }
  if (fvalue13 <= fvalue)
  {
    fvalue = fvalue13;
  }
  if (fvalue <= fvalue5)
  {
    fvalue5 = fvalue;
  }
  fvalue5 = fvalue5 + fvalue16;
  for (offset = 2; offset != (-1); offset = offset + (-1))
  {
  }

  fvalue7 = value2->f_4c * value2->f_34;
  fvalue = value2->f_40 * (-value2->f_60);
  fvalue18 = value2->f_54 * value2->f_40;
  fvalue11 = fvalue7 + fvalue;
  fvalue7 = fvalue7 + fvalue18;
  fvalue13 = value2->f_3c * (-value2->f_58);
  fvalue16 = value2->f_4c * value2->f_3c;
  fvalue2 = value2->f_48 * (-value2->f_60);
  fvalue10 = value2->f_54 * value2->f_48;
  fvalue12 = value2->f_34 * (-value2->f_58);
  fvalue20 = fvalue16 + fvalue2;
  fvalue14 = fvalue10 + fvalue13;
  fvalue19 = fvalue18 + fvalue12;
  fvalue = fvalue + fvalue12;
  fvalue2 = fvalue2 + fvalue13;
  fvalue16 = fvalue16 + fvalue10;
  fvalue12 = fvalue11;
  if (fvalue11 <= fvalue7)
  {
    fvalue12 = fvalue7;
  }
  fvalue10 = fvalue19;
  if (fvalue19 <= fvalue)
  {
    fvalue10 = fvalue;
  }
  if (fvalue10 <= fvalue12)
  {
    fvalue10 = fvalue12;
  }
  fvalue10 = fvalue10 + value2->f_28;
  fvalue12 = fvalue20;
  if (fvalue20 <= fvalue16)
  {
    fvalue12 = fvalue16;
  }
  fvalue13 = fvalue14;
  if (fvalue14 <= fvalue2)
  {
    fvalue13 = fvalue2;
  }
  if (fvalue13 <= fvalue12)
  {
    fvalue13 = fvalue12;
  }
  fvalue13 = fvalue13 + fvalue15;
  if (fvalue11 <= fvalue7)
  {
    fvalue7 = fvalue11;
  }
  if (fvalue19 <= fvalue)
  {
    fvalue = fvalue19;
  }
  if (fvalue <= fvalue7)
  {
    fvalue7 = fvalue;
  }
  fvalue7 = fvalue7 + value2->f_28;
  if (fvalue20 <= fvalue16)
  {
    fvalue16 = fvalue20;
  }
  if (fvalue14 <= fvalue2)
  {
    fvalue2 = fvalue14;
  }
  if (fvalue2 <= fvalue16)
  {
    fvalue16 = fvalue2;
  }
  fvalue12 = value2->f_64 - value->f_64;
  fvalue16 = fvalue16 + fvalue15;
  fvalue15 = value2->f_6c - value->f_6c;
  fvalue2 = 0.0f;
  if (fvalue12 < 0.0f)
  {
    if (fvalue10 < fvalue8)
    {
      return;
    }
    if ((fvalue6 < fvalue7) && ((fvalue2 = (fvalue6 - fvalue7) / fvalue12, fvalue2 < 0.0f)))
    {
      fvalue2 = 0.0f;
    }
    if ((fvalue8 < fvalue10) && ((fvalue = (fvalue8 - fvalue10) / fvalue12, fvalue < 3.4028235e+38f)))
      goto label_1;
  }
  fvalue = 3.4028235e+38f;
  label_1:
  if (0.0f < fvalue12)
  {
    if (fvalue6 < fvalue7)
    {
      return;
    }
    if ((fvalue10 < fvalue8) && ((fvalue8 = (fvalue8 - fvalue10) / fvalue12, fvalue2 <= fvalue8)))
    {
      fvalue2 = fvalue8;
    }
    if ((fvalue7 < fvalue6) && ((fvalue12 = (fvalue6 - fvalue7) / fvalue12, fvalue12 < fvalue)))
    {
      fvalue = fvalue12;
    }
  }

  if (fvalue15 < 0.0f)
  {
    if (fvalue13 < fvalue5)
    {
      return;
    }
    if ((fvalue9 < fvalue16) && ((fvalue12 = (fvalue9 - fvalue16) / fvalue15, fvalue2 <= fvalue12)))
    {
      fvalue2 = fvalue12;
    }
    if ((fvalue5 < fvalue13) && ((fvalue12 = (fvalue5 - fvalue13) / fvalue15, fvalue12 < fvalue)))
    {
      fvalue = fvalue12;
    }
  }
  if (0.0f < fvalue15)
  {
    if (fvalue9 < fvalue16)
    {
      return;
    }
    if ((fvalue13 < fvalue5) && ((fvalue12 = (fvalue5 - fvalue13) / fvalue15, fvalue2 <= fvalue12)))
    {
      fvalue2 = fvalue12;
    }
    if ((fvalue16 < fvalue9) && ((fvalue15 = (fvalue9 - fvalue16) / fvalue15, fvalue15 < fvalue)))
    {
      fvalue = fvalue15;
    }
  }
  if (fvalue2 <= fvalue)
  {
    fvalue15 = 0.0f;
    if ((fvalue2 < 3.0f) && ((fvalue15 = 2.0f, 1.5f <= fvalue2)))
    {
      fvalue15 = 1.5f / fvalue2;
    }
    if (fvalue15 <= value5->f_44)
    {
      return;
    }
    if (value3 != (-1))
    {
      value5->f_51 = (s8) value3;
    }
    value5->f_44 = fvalue15;
  }
  return;
}
