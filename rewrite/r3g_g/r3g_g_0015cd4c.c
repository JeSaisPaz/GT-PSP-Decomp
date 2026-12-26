/* GT PSP EBOOT 0x0015cd4c - leaf helper */
#include "r3g_g.h"

void r3g_g_0015cd4c(u32 value)
{
  R4uObj_0015cd4c_tmp *tmp;
  s32 tmp2;
  float fval;
  float fval2;
  float fval3;
  float fval4;
  float fval5;
  float fval6;
  float fval7;
  float fval8;
  tmp2 = 0;
  fval8 = 1.0f;
  fval7 = 0.1f;
  fval6 = 500.0f;
  fval4 = 0.016683333f;
  do
  {
    tmp = r3g_callee_00151300(value, tmp2);
    fval = tmp->f_30 * fval7;
    fval2 = tmp->f_f8;
    fval3 = tmp->f_fc;
    fval5 = 1.0f;
    if (fval < 0.0f)
    {
      fval = -fval;
    }
    if (fval <= 2.0f)
    {
      fval5 = fval - fval8;
    }
    fval = (float) r3g_callee_0031acfc(1.0f);
    fval = (fval5 + 1.0f) * fval;
    fval3 = fval3 + ((((((fval + fval) - 1.0f) - fval2) * fval6) + (fval3 * (-10.0f))) * fval4);
    fval2 = fval2 + (fval3 * fval4);
    if (1.0f < fval2)
    {
      fval2 = 1.0f;
      label_1:
      fval3 = 0.0f;

    }
    else
      if (fval2 < (-1.0f))
    {
      fval2 = -1.0f;
      goto label_1;
    }
    tmp2 = tmp2 + 1;
    tmp->f_fc = fval3;
    tmp->f_f8 = fval2;
    if (tmp2 == 4)
    {
      return;
    }
  }
  while (1);
}
