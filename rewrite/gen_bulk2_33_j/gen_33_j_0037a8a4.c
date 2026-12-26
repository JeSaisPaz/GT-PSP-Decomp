/* GT PSP EBOOT 0x0037a8a4 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037a8a4(s32 value)
{
  if ((gen_arru8_00492bd9[value] & 1) != 0)
  {
    value = value + 0x20;
  }
  return value;
}
