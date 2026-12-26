/* GT PSP EBOOT 0x0015ae04 - leaf helper */
#include "r3g_g.h"

void r3g_g_0015ae04(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, R4uObj_0015ae04_object6 *object6, R4uObj_0015ae04_object7 *object7, R4uObj_0015ae04_object8 *object8, R4uObj_0015ae04_object9 *object9, R4uObj_0015ae04_object10 *object10, R4uObj_0015ae04_object11 *object11)
{
  float fval;
  fval = (float) r3g_callee_00345d7c(fvalue2 * fvalue);
  object6->f_0 = (((fval + fval) * fvalue4) / fvalue3) * (0.3f / fvalue3);
  object7->f_0 = (0.3f / fvalue3) * (((fval + fval) * fvalue5) / fvalue3);
  object8->f_0 = object6->f_0 * 1.9999999f;
  object9->f_0 = object7->f_0 * 1.9999999f;
  object10->f_0 = 0x3e99999a;
  object11->f_0 = 0x3f333333;
  return;
}
