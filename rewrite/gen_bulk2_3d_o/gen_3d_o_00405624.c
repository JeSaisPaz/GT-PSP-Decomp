/* GT PSP EBOOT 0x00405624 - leaf helper */
#include "gen_bulk2_3d_o.h"

void gen_3d_o_00405624(GenObj_3d_o_arg0_326c15 *value, u32 value2)
{
  value->f_150 = (value->f_150 & 0xfffffffb) | ((value2 & 1) << 2);
  return;
}
