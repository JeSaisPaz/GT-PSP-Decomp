/* GT PSP EBOOT 0x002d7938 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_attachbody_002d7938(u32 value, u32 value2)
{
  GenObj_2c_c_002d7938_tmp *entry;
  entry = gen_callee_002d7278(value, gen_str_0048cdd0);
  if (entry != 0)
  {
    entry->f_8c = 1;
    entry->f_94 = value2;
    entry->f_90 = 0;
    sceKernelDcacheWritebackInvalidateAll();
  }
  return (u8) (entry != 0);
}
