/* GT PSP EBOOT 0x00355334 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00355334(GenObj_33_e_arg0_61ed16 *value)
{
  u32 *handle;
  u32 word;
  word = 0;
  if (value->f_240 != '\0')
  {
    word = value->f_23c;
  }
  handle = GT_LOAD_P(void, value->f_5c);
  *handle = (word & 7) | 0x53000000;
  GT_STORE_P(value->f_5c , ((void *) handle) + 4);
  return;
}
