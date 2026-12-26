/* GT PSP EBOOT 0x002d80f8 - leaf helper */
#include "gen_bulk2_2c_c.h"

u8 *fn_str_findconf_002d80f8(u32 value, s32 value2)
{
  GenObj_2c_c_002d80f8_tmp *entry;
  s32 offset;
  u8 *handle;
  entry = gen_callee_002d7278(value, gen_str_0048ce8c);
  handle = 0;
  if ((((entry != 0) && (GT_LOAD_P(void, entry->f_68) != 0)) && ((-1) < value2)) && (value2 <= (entry->f_6c + (-1))))
  {
    offset = *((s32 *) (((value2 * 0xc) + GT_LOAD_P(void, entry->f_68)) + 0x10));
    handle = gen_arru8_0048ce14;
    if (offset != 0)
    {
      handle = GT_LOAD_P(void, entry->f_14) + offset;
    }
  }
  return handle;
}
