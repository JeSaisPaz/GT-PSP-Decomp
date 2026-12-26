/* GT PSP EBOOT 0x0014601c - leaf helper */
#include "r3g_g.h"

void r3g_g_0014601c(R4uObj_0014601c_value *value)
{
  s32 tmp;
  u32 tmp2;
  R4uObj_0014601c_tmp3 *tmp3;
  tmp3 = GT_LOAD_P(void, value->f_8);
  if (tmp3->f_510 == '\0')
  {
    if ((0.2777778f < tmp3->f_6c4) || (0.0f < tmp3->f_534))
    {
      tmp2 = 1;
      if (tmp3->f_5f8 != '\0')
      {
        return;
      }
      goto label_1;
    }
    if ((-0.2777778f) <= tmp3->f_6c4)
    {
      return;
    }
  }
  tmp2 = 0;
  if (tmp3->f_5f8 == '\0')
  {
    return;
  }
  label_1:
  r3g_callee_00159cac(value, tmp2);

  tmp = r3g_callee_00157bc4(gt_ptr_from_u32(value->f_c + 0x270));
  if (tmp != 0)
  {
    tmp3->f_5f9 = 2;
  }
  return;
}
