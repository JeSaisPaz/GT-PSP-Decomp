/* GT PSP EBOOT 0x003547f8 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003547f8(u32 value)
{
  gen_data_00568e74 = value;
  gen_data_00568e6c = gen_data_00568e6c | 0x100;
  return;
}
