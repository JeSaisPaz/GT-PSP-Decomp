/* GT PSP EBOOT 0x003baed0 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003baed0(GenObj_38_e_arg0_9d3597 *value, void *value2, GenObj_38_e_arg0_9d3597 *value3)
{
  if (value2 != value)
  {
    do
    {
      gen_callee_003917d8(value, value3);
      gen_callee_003bacf0(((void *) value) + 4, ((void *) value3) + 4);
      value->f_10 = value3->f_10;
      value = ((void *) value) + 0x14;
    }
    while (value2 != value);
  }
  return;
}
