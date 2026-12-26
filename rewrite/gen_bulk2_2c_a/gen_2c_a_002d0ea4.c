/* GT PSP EBOOT 0x002d0ea4 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002d0ea4(GenObj_2c_a_arg0_b9cb58 *value)
{
  GenObj_2c_a_002d0ea4_ptr *entry;
  s32 offset;
  entry = (void *) (((void *) value) + 0x9c);
  offset = 4;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry = ((void *) entry) + 0x10;
  }
  while (offset != 0);
  gen_callee_00332018(value, 0, 0x80);
  value->f_dc = 0;
  GT_STORE_P(value->f_80 , gen_code_002d05ec);
  value->f_85 = 0;
  value->f_e4 = 0;
  value->f_e0 = 0;
  value->f_84 = 0;
  return;
}
