/* GT PSP EBOOT 0x00353154 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00353154(s32 value)
{
  gen_arru8_00567ffb[value * 0x28] = 1;
  gen_data_00568e6c = gen_data_00568e6c | 0x400;
  return;
}
