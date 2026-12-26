/* GT PSP EBOOT 0x002cd660 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd660(GenObj_2c_a_arg0_eb6779 *value)
{
  GenObj_2c_a_002cd660_tmp *entry;
  entry = (((void *) value) + (value->f_1c0 * 0x50)) + 0x80;
  gen_callee_0034a648(entry);
  entry->f_40 = 0;
  entry->f_48 = 0;
  entry->f_44 = 0;
  gen_callee_0034a734(value, ((void *) value) + 0x40);
  return;
}
