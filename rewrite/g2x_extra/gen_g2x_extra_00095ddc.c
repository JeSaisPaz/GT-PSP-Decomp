/* GT PSP EBOOT 0x00095ddc - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00095ddc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004defec = 0x3f800000;
    gen_data_004defe0 = 0x40a00000;
    gen_data_004defe4 = 0x3e19999a;
    gen_data_004defe8 = 0x3f800000;
  }
  return;
}
