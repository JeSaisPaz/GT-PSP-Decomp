/* GT PSP EBOOT 0x00353e40 - leaf helper */
#include "gen_bulk2_33_e.h"

u32 gen_33_e_00353e40(float red, float green, float blue, float alpha)
{
  return gen_pack_rgba(red, green, blue, alpha);
}
