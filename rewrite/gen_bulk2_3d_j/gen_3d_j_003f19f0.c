/* GT PSP EBOOT 0x003f19f0 - leaf helper */
#include "gen_bulk2_3d_j.h"

void gen_3d_j_003f19f0(GenObj_3d_j_arg0_6ddb10 *value, u32 value2)
{
  value->f_138 = (value->f_138 & 0xffffffef) | ((value2 & 1) << 4);
  return;
}
