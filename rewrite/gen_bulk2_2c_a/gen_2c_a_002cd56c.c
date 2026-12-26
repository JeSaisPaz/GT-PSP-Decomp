/* GT PSP EBOOT 0x002cd56c - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd56c(GenObj_2c_a_arg0_eb6779 *value)
{
  s32 offset;
  GenObj_2c_a_002cd56c_tmp3 *entry;
  GenObj_2c_a_002cd56c_tmp3 *entry2;
  offset = value->f_1c0;
  entry2 = (((void *) value) + ((offset + 1) * 0x50)) + 0x80;
  entry = (((void *) value) + (offset * 0x50)) + 0x80;
  if (offset < 4)
  {
    value->f_1c0 = offset + 1;
    gen_callee_0034a734(entry2, entry);
    entry2->f_40 = entry->f_40;
    entry2->f_44 = entry->f_44;
    entry2->f_48 = entry->f_48;
  }
  return;
}
