/* GT PSP EBOOT 0x00150ff8 - leaf helper */
#include "r3g_g.h"

void r3g_g_00150ff8(R4uObj_00150ff8_value *value)
{
  R4uObj_00150ff8_tmp *tmp;
  R4uObj_00150ff8_tmp2 *tmp2;
  s32 tmp3;
  s32 tmp4;
  R4uObj_00150ff8_tmp5 *tmp5;
  float fval;
  float fval2;
  float fval3;
  tmp3 = 0;
  fval = (float) r3g_callee_0015149c(value);
  tmp5 = GT_LOAD_P(void, value->f_8);
  tmp4 = value->f_c;
  do
  {
    tmp = r3g_callee2_00151300(value, tmp3);
    fval2 = tmp->f_34;
    tmp2 = (R4uObj_00150ff8_tmp2 *) gt_ptr_from_u32((u32) (((tmp3 >> 1) * 4) + tmp4));
    if (fval2 < 0.0f)
    {
      fval2 = -fval2;
    }
    fval3 = (fval2 * ((tmp2->f_13a0 * tmp2->f_318) * tmp->f_84)) * r3g_data_004ef430; /* the EBOOT's order */
    if (tmp5->f_538 == 0.0f)
    {
      fval3 = 0.0f;
    }
    fval2 = tmp->f_ac + (fval * (fval3 - (((fval2 + r3g_data_004ef438) * r3g_data_004ef434) * (tmp->f_ac + r3g_data_004ef43c))));
    if (1.0f < fval2)
    {
      fval2 = 1.0f;
    }
    else
      if (fval2 < 0.0f)
    {
      fval2 = 0.0f;
    }
    tmp3 = tmp3 + 1;
    tmp->f_ac = fval2;
  }
  while (tmp3 != 4);
  return;
}
