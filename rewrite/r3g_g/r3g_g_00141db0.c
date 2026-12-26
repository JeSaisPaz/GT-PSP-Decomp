/* GT PSP EBOOT 0x00141db0 - leaf helper */
#include "r3g_g.h"

void r3g_g_00141db0(R4uObj_00141db0_value *value)
{
  R4uObj_00141db0_tmp *tmp;
  float fval;
  float fval2;
  float fval3;
  float fval4;
  tmp = GT_LOAD_P(void, value->f_8);
  fval4 = tmp->f_714;
  fval2 = (float) r3g_callee_0015149c(value);
  fval = tmp->f_718;
  fval3 = (fval2 * 111.111115f) + fval;
  fval2 = fval - (fval2 * 111.111115f);
  if (fval < fval4)
  {
    tmp->f_718 = fval3;
    if (fval3 <= fval4)
    {
      fval = tmp->f_720;
      goto label_1;
    }
    label_2:
    tmp->f_718 = fval4;

  }
  else
  {
    tmp->f_718 = fval2;
    if (fval2 < fval4)
      goto label_2;
  }
  fval = tmp->f_720;
  label_1:
  fval2 = tmp->f_71c + ((((tmp->f_6b8 - fval) * 200.0f) + (tmp->f_71c * (-20.0f))) * 0.016683333f);

  tmp->f_71c = fval2;
  tmp->f_720 = fval + (fval2 * 0.016683333f);
  return;
}
