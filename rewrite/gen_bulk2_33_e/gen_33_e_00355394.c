/* GT PSP EBOOT 0x00355394 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00355394(GenObj_33_e_arg0_22ecf8 *value)
{
  u32 *handle;
  handle = GT_LOAD_P(void, value->f_5c);
  *handle = (value->f_4c & 1) | 0x50000000;
  GT_STORE_P(value->f_5c , ((void *) handle) + 4);
  return;
}
