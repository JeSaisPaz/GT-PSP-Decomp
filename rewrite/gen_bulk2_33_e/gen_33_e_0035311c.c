/* GT PSP EBOOT 0x0035311c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_0035311c(u32 value)
{
  gen_data_00568e48 = gen_data_00568e48 & (~value);
  return;
}
