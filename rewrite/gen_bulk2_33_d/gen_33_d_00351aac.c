/* GT PSP EBOOT 0x00351aac - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00351aac(u32 value, u32 value2)
{
  u32 result;
  result = gen_callee_0035196c(value, value2, gen_arru8_00569048);
  gen_data_00568e6c = gen_data_00568e6c | 0x80;
  gen_data_0056907c = result | gen_data_0056907c;
  gen_data_00569078 = result | gen_data_00569078;
  return;
}
