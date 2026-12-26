/* GT PSP EBOOT 0x003544d0 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003544d0(u32 value, u32 value2, u32 value3)
{
  gen_data_00568f00 = value;
  gen_data_00568e6c = gen_data_00568e6c | 0x800;
  gen_data_00568ef8 = value2;
  gen_data_00568efc = value3;
  return;
}
