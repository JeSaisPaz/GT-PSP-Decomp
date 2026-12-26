/* GT PSP EBOOT 0x00143918 - leaf helper */
#include "r3g_g.h"

float r3g_g_00143918(R4uObj_00143918_value *value, R4uObj_00143918_object2 *object2)
{
  R4uObj_00143918_tmp *tmp;
  s32 tmp2;
  R4uObj_00143918_tmp3 *tmp3;
  float fval;
  float fval2;
  float fval3;
  fval3 = 0.0f;
  tmp2 = 0;
  fval2 = 0.0f;
  tmp3 = GT_LOAD_P(void, value->f_8);
  do
  {
    tmp = r3g_callee2_00151300(value, tmp2);
    fval = tmp->f_34;
    tmp2 = tmp2 + 1;
    if (fval < fval2)
    {
      fval = -fval;
    }
    fval3 = fval3 + fval;
  }
  while (tmp2 != 2);
  object2->f_0 = ((fval3 * 0.5f) * 0.011999999f) + 0.4f;
  return tmp3->f_5f4 * 0.25f;
}
