/* GT PSP EBOOT 0x003531ac - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003531ac(u32 value)
{
  gen_data_00568e6c = gen_data_00568e6c | 1;
  gen_data_00568e44 = gen_data_00568e44 | value;
  return;
}
