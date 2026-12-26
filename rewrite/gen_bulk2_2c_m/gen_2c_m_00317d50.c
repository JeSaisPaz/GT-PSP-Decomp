/* GT PSP EBOOT 0x00317d50 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00317d50(GenObj_2c_m_arg0_aaaba1 *value)
{
  float fvalue;
  float fvalue2;
  gen_callee2_003304e0(gt_u32_from_ptr(value));
  fvalue = (float) gen_callee_003170f4(((void *) value) + 0x98);
  gen_callee_00317bec(((void *) value) + 0x28);
  fvalue2 = ((float) ((s32) (fvalue * 64.0f))) * 0.015625f;
  value->f_8c = (fvalue + value->f_90) - value->f_84;
  if ((1.0f <= value->f_90) || (value->f_84 < fvalue))
  {
    if (fvalue2 < 0.0f)
    {
      fvalue2 = 0.0f;
    }
    else
      if (1.0f <= fvalue2)
    {
      fvalue2 = 1.0f;
    }
    value->f_88 = fvalue2;
  }
  else
  {
    value->f_8c_u32 = 0;
  }
  value->f_84 = fvalue;
  value->f_90_u32 = 0;
  gen_callee_00317c8c(((void *) value) + 0x78);
  return gen_callee_0033057c(value);
}
