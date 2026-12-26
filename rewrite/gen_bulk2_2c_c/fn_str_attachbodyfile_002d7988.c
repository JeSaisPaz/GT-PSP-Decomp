/* GT PSP EBOOT 0x002d7988 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_attachbodyfile_002d7988(u32 value, void *value2, u32 value3)
{
  GenObj_2c_c_002d7988_tmp *entry;
  entry = gen_callee_002d7278(value, gen_str_0048cddc);
  if (entry != 0)
  {
    entry->f_8c = 2;
    entry->f_90 = value3;
    gen_callee_002d49ec(((void *) entry) + 0x98, value2, 0x100);
    GT_STORE_P(entry->f_94 , ((void *) entry) + 0x98);
  }
  return (u8) (entry != 0);
}
