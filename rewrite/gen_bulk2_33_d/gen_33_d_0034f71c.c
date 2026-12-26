/* GT PSP EBOOT 0x0034f71c - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0034f71c(s8 value, s32 value2, s32 value3, s32 value4)
{
  s32 offset;
  s32 offset2;
  gen_data_004dcdb8 = (value2 + 0x18) * 0x1000000;
  offset = (value3 + 0x18) * 0x1000000;
  offset2 = (value4 + 0x18) * 0x1000000;
  if (value == '\0')
  {
    gen_data_004dcda8 = 0xb000000;
    gen_data_004dcdb8 = 0xb000000;
    return;
  }
  gen_data_004dcdc0 = offset2 + 1;
  gen_data_004dcdb0 = offset2;
  gen_data_004dcdbc = offset + 1;
  gen_data_004dcda8 = gen_data_004dcdb8 + 1;
  gen_data_004dcdac = offset;
  return;
}
