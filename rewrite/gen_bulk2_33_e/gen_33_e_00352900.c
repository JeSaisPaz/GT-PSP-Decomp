/* GT PSP EBOOT 0x00352900 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00352900(GenObj_33_e_arg0_8e5fb2 *value)
{
  s32 *handle;
  handle = ((void *) (((void *) value) + (value->f_d10 * 4))) + 0xd00;
  *handle = (*handle) + (-0x40);
  value->f_d18 = value->f_d18 | value->f_d20;
  value->f_d1c = value->f_d1c | value->f_d24;
  return;
}
