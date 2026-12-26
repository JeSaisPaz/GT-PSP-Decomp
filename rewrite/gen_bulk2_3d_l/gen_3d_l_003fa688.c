/* GT PSP EBOOT 0x003fa688 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003fa688(GenObj_3d_l_arg0_533db7 *value, u32 value2)
{
  value->f_60 = (value->f_60 & 0xfffffffb) | ((value2 & 1) << 2);
  return;
}
