/* GT PSP EBOOT 0x004023f8 - leaf helper */
#include "gen_bulk2_3d_n.h"

u32 gen_3d_n_004023f8(GenObj_3d_n_arg0_a9c64b *value)
{
  return (value->f_140 & 0x1f) >> 4;
}
