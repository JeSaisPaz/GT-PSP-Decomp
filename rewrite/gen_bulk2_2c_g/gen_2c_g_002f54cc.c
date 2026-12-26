/* GT PSP EBOOT 0x002f54cc - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f54cc(GenObj_2c_g_arg0_f0bf45 *value, u32 value2)
{
  GenObj_2c_g_002f54cc_tmp *entry;
  u32 word;
  entry = gen_callee_0043cc90(value->f_34, value->f_12, value2);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = entry->f_4;
  }
  return word;
}
