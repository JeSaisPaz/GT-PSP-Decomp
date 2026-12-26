/* GT PSP EBOOT 0x0013d784 - leaf helper */
#include "r3g_g.h"

void r3g_g_0013d784(float fvalue, float fvalue2, float fvalue3, float fvalue4, R4uObj_0013d784_object5 *object5, R4uObj_0013d784_object6 *object6, R4uObj_0013d784_object7 *object7)
{
  float fval;
  float fval2;
  float fval3;
  object7->f_0 = 0.0f;
  object6->f_0 = 0.0f;
  object5->f_0 = 0.0f;
  if ((((fvalue2 != 0.0f) && (fvalue4 != 0.0f)) && (fvalue != 0.0f)) && (((fvalue3 != 0.0f) && (fvalue < fvalue3)) && ((fval3 = (fvalue2 * fvalue3) - (fvalue4 * fvalue), fvalue2 < fvalue4))))
  {
    if (0.0f < fval3)
    {
      fval = ((fvalue3 * fvalue2) * fvalue2) - ((fvalue * fvalue4) * fvalue4);
      if (fval <= 0.0f)
      {
        fval = fval / (fval3 + fval3);
        fval3 = ((fvalue2 * fvalue4) * (fvalue4 - fvalue2)) / fval3;
        fval2 = -(fval * fval);
        fval = (float) r3g_callee_00345d7c(fval3);
        object7->f_0 = fval;
        fval2 = fval2 / fval3;
        object5->f_0 = fval2;
        fval = object7->f_0;
        fval3 = (float) r3g_callee_00345d7c(-fval2);
        object6->f_0 = (-fval) * fval3;
      }
    }
  }
  return;
}
