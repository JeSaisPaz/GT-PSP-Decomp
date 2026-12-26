/* GT PSP EBOOT 0x003f1a30 - leaf helper */
#include "gen_bulk2_3d_j.h"

void gen_3d_j_003f1a30(GenObj_3d_j_arg0_6ddb10 *value, u32 value2)
{
  value->f_138 = (value->f_138 & 0xffffffbf) | ((value2 & 1) << 6);
  return;
}
