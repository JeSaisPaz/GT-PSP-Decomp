/* GT PSP EBOOT 0x00402404 - leaf helper */
#include "gen_bulk2_3d_n.h"

void gen_3d_n_00402404(GenObj_3d_n_arg0_a9c64b *value, u32 value2)
{
  value->f_140 = (value->f_140 & 0xffffffef) | ((value2 & 1) << 4);
  return;
}
