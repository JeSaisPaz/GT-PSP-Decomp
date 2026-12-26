/* GT PSP EBOOT 0x00353138 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00353138(u32 value)
{
  gen_data_00569078 = gen_data_00569078 & (~value);
  return;
}
