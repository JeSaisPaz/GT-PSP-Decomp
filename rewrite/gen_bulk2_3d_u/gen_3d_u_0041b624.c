/* GT PSP EBOOT 0x0041b624 - leaf helper */
#include "gen_bulk2_3d_u.h"

void gen_3d_u_0041b624(GenObj_3d_u_arg0_5f5451 *value, s32 value2)
{
  value->f_4 = (value->f_4 & 0xff) | (value2 << 8);
  return;
}
