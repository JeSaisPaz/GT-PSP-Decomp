/* GT PSP EBOOT 0x003d8bec - leaf helper */
#include "gen_bulk2_3d_b.h"

u32 gen_3d_b_003d8bec(GenObj_3d_b_arg0_88fed1 *value)
{
  u32 word;
  word = 3;
  if (value->f_400 != 0)
  {
    word = 0xc;
  }
  return word;
}
