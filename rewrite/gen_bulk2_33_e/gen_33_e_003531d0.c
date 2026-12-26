/* GT PSP EBOOT 0x003531d0 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003531d0(u32 value)
{
  gen_data_00568e6c = gen_data_00568e6c | 0x80;
  gen_data_0056907c = gen_data_0056907c | value;
  return;
}
