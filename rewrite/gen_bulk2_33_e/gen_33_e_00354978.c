/* GT PSP EBOOT 0x00354978 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354978(u32 value, u32 value2, u32 value3, u32 value4)
{
  gen_u16_00568f40 = value;
  gen_data_00568e6c = gen_data_00568e6c | 8;
  gen_u16_00568f42 = value2;
  gen_u16_00568f44 = value3;
  gen_u16_00568f46 = value4;
  return;
}
