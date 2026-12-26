/* GT PSP EBOOT 0x0033cc18 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033cc18(GenObj_33_a_nt_arg0_a02d85 *value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_bd4cc2 *value4, s32 value5)
{
  (void) value2;
  (void) value3;
  if (value5 == 0x10)
  {
    if (value4->f_8 == 0)
    {
      value->f_944 = 0;
      return;
    }
    if (value4->f_8 == 1)
    {
      value->f_944 = 1;
    }
  }
  return;
}
