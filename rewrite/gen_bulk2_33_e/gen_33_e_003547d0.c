/* GT PSP EBOOT 0x003547d0 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003547d0(u32 value)
{
  gen_data_00568e78 = value;
  gen_data_00568e6c = gen_data_00568e6c | 0x100;
  return;
}
