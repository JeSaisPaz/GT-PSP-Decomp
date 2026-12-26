/* GT PSP EBOOT 0x003fa6a8 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003fa6a8(GenObj_3d_l_arg0_533db7 *value, u32 value2)
{
  value->f_60 = (value->f_60 & 0xfffffff7) | ((value2 & 1) << 3);
  return;
}
