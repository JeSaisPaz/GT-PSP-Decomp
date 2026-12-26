/* GT PSP EBOOT 0x00313afc - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00313afc(s32 value)
{
  GenObj_2c_l_00313afc_ptr *entry;
  s32 offset;
  gen_callee_0030c38c();
  if (0 < ((s32) gen_data_004dca30))
  {
    entry = (void *) gen_arru8_0055fc88;
    offset = 0;
    do
    {
      entry->f_38 = value;
      gen_callee2_0031bbec(value + 0xa0, ((void *) entry) + 0x3c);
      offset = offset + 1;
      entry = ((void *) entry) + 0x130;
    }
    while (((s32) (__INTPTR_TYPE__) offset) < ((s32) (__INTPTR_TYPE__) gen_data_004dca30));
  }
  return;
}
