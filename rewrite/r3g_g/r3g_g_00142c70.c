/* GT PSP EBOOT 0x00142c70 - leaf helper */
#include "r3g_g.h"
#include "../include/gt_fpu.h"

void r3g_g_00142c70(u32 value)
{
  R4uObj_00142c70_tmp *tmp;
  s32 tmp2;
  float fval;
  float fval2;
  u32 tmp3;
  float fval3;
  float fval4;
  float fval5;
  tmp2 = 0;
  fval5 = 0.4f;
  do
  {
    tmp = r3g_callee_00151300(value, tmp2);
    fval3 = tmp->f_30;
    fval4 = tmp->f_2c;
    tmp2 = tmp2 + 1;
    fval2 = (float) r3g_callee_00345d7c((fval4 * fval4) + (fval3 * fval3));
    tmp3 = 0;
    fval = 1.0f;
    if (fval2 < 2.777778f)
    {
      fval = 0.0f;
      if (0.2777778f < fval2)
      {
        fval = (fval2 - 0.2777778f) * fval5;
      }
    }
    tmp->f_70 = fval;
    if (fval != 0.0f)
    {
      tmp3 = gt_fpu_bits(r3g_callee_00346430(-fval4, fval3));
    }
    tmp->f_28 = tmp3;
  }
  while (tmp2 != 4);
  return;
}
