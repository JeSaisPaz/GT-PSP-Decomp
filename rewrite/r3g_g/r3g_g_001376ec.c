/* GT PSP EBOOT 0x001376ec - leaf helper */
#include "r3g_g.h"

void r3g_g_001376ec(float fvalue, R4uObj_001376ec_object2 *object2, s32 value3, u8 value4)
{
  s32 tmp;
  R4uObj_001376ec_tmp2 *tmp2;
  float fval;
  float fval2;
  tmp2 = GT_LOAD_P(void, object2->f_8);
  if (value3 == (-1))
  {
    return;
  }
  if (value3 == 1)
  {
    label_1:
    fval2 = fvalue / 10000.0f;

    label_2:
    if (1.0f < fval2)
    {
      fval2 = 1.0f;
    }
    else
      if (fval2 < 0.2f)
    {
      fval2 = 0.0f;
    }

    if (value3 != 0)
    {
      fval = tmp2->f_740;
      goto label_3;
    }
    tmp = r3g_callee_00149050(object2->f_0);
    if (tmp == 0)
    {
      fval = tmp2->f_740;
      goto label_3;
    }
    fval2 = fval2 * 0.5f;
  }
  else
  {
    if (value3 != 2)
    {
      fval2 = 0.0f;
      if (value3 == 0)
        goto label_1;
      goto label_2;
    }
    fval2 = fvalue / 50.0f;
    if (fval2 < 0.0f)
    {
      fval2 = -fval2;
    }
    if (0.2f <= fval2)
      goto label_2;
    fval2 = 0.2f;
  }
  fval = tmp2->f_740;
  label_3:
  if (fval < fval2)
  {
    tmp2->f_749 = value4;
    tmp2->f_740 = fval2;
    tmp2->f_748 = (s8) value3;
  }

  return;
}
