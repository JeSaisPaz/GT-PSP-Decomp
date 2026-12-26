/* GT PSP EBOOT 0x004023e4 - leaf helper */
#include "gen_bulk2_3d_n.h"

void gen_3d_n_004023e4(GenObj_3d_n_arg0_a9c64b *value, u32 value2)
{
  value->f_140 = (value->f_140 & 0xfffffff7) | ((value2 & 1) << 3);
  return;
}
