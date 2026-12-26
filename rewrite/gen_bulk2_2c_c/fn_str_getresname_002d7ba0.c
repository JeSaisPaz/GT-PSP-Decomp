/* GT PSP EBOOT 0x002d7ba0 - leaf helper */
#include "gen_bulk2_2c_c.h"

u8 *fn_str_getresname_002d7ba0(u32 value)
{
  GenObj_2c_c_002d7ba0_tmp *entry;
  u8 *handle;
  entry = gen_callee_002d7278(value, gen_str_0048ce08);
  handle = gen_arru8_0048ce14;
  if (entry != 0)
  {
    handle = GT_LOAD_P(void, entry->f_18);
  }
  return handle;
}
