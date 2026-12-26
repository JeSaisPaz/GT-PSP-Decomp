/* GT PSP EBOOT 0x00355360 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00355360(GenObj_33_e_arg0_053e85 *value)
{
  u32 word;
  u32 *handle;
  handle = GT_LOAD_P(void, value->f_5c);
  word = value->f_74;
  if (value->f_78 == 1)
  {
    word = value->f_74 ^ 1;
  }
  value->f_7c = word;
  *handle = (word & 1) | 0x9b000000;
  GT_STORE_P(value->f_5c , ((void *) handle) + 4);
  return;
}
