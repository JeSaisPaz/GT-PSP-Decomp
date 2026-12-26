/* GT PSP EBOOT 0x003544b4 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003544b4(u32 value)
{
  gen_data_00568f00 = value;
  gen_data_00568e6c = gen_data_00568e6c | 0x800;
  return;
}
