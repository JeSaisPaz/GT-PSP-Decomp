/* GT PSP EBOOT 0x00353e68 - leaf helper */
#include "gen_bulk2_33_e.h"

u32 gen_33_e_00353e68(const float *color)
{
  return gen_pack_rgba(color[0], color[1], color[2], color[3]);
}
