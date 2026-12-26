/* GT PSP EBOOT 0x0014963c - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_0014963c(GenObj_r3_rows_arg0_bd4cc2 *value, s32 value2)
{
  GenObj_r3_rows_0014963c_tmp *entry;
  u32 word;
  if ((value2 < value->f_8) && ((entry = gen_callee_00148f40(value, value2), entry->f_4 != 0)))
  {
    entry->f_8 = 0;
    entry = gen_callee2_00148f40(value, value2);
    entry->f_4_u32 = 0;
    gen_callee_00155f1c(value, value2);
    gen_callee_00154d50(value, value2);
    word = 1;
  }
  else
  {
    word = 0;
  }
  return word;
}
