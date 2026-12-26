/* GT PSP EBOOT 0x00318820 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318820(GenObj_2c_m_arg0_9552d8 *value, u32 value2, u32 value3, s32 value4)
{
  u32 offset;
  (void) value2;
  gen_callee_00330d40(((void *) value) + 4);
  if (value4 < 1)
  {
    if (value4 == 0)
    {
      if (value3 != 0)
      {
        value->f_10 = value3;
        goto label_1;
      }
      offset = value->f_10;
    }
    else
    {
      offset = value->f_10;
    }
    value3 = offset - value3;
    value4 = (value->f_14 - value4) - ((u32) (offset < value3));
  }
  value->f_10 = value3;
  label_1:
  value->f_14 = value4;

  gen_callee_00330d80(((void *) value) + 4);
  gen_callee2_0031868c(value, 0, value3, value4);
  return;
}
