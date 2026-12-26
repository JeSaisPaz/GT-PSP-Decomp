/* GT PSP EBOOT 0x0031cba0 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031cba0(GenObj_2c_o_arg0_47b7f0 *object)
{
  GenObj_2c_o_0031cba0_ptr *entry;
  s32 offset;
  object->f_0 = 0x1c;
  offset = 0;
  entry = (void *) object;
  do
  {
    offset = offset + 1;
    entry->f_2 = 0;
    entry = (void *) (&entry->f_2);
  }
  while (offset != 0xc);
  object->f_8 = 1;
  return;
}
