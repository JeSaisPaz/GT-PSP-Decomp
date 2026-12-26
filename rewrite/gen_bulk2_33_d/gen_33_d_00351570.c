/* GT PSP EBOOT 0x00351570 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00351570(u32 value)
{
  gen_data_005690c0 = 0xffff;
  if (value < 0x10000)
  {
    gen_data_005690c0 = value;
  }
  return;
}
