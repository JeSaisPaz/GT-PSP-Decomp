/* GT PSP EBOOT 0x003ecb5c - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ecb5c(GenObj_3d_i_arg0_0b7734 *value, u32 value2)
{
  value->f_12c = (value->f_12c & 0xfffffffe) | (value2 & 1);
  return;
}
