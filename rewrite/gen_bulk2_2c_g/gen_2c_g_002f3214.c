/* GT PSP EBOOT 0x002f3214 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f3214(GenObj_2c_g_arg0_5a7dc7 *value)
{
  GenObj_2c_g_002f3214_tmp *entry;
  s32 offset;
  s32 offset2;
  if (value->f_34 != 0)
  {
    offset2 = 0;
    offset = 0;
    entry = GT_LOAD_P(GenObj_2c_g_002f3214_tmp, value->f_38);
    while (1)
    {
      offset2 = offset2 + 1;
      entry = ((void *) entry) + offset;
      offset = offset + 0x1c;
      gen_callee_002f3148(entry, value->f_2c + (((u32) entry->f_6) * 0xc));
      if (((s32) ((u32) value->f_34_u16)) <= offset2)
        break;
      entry = GT_LOAD_P(GenObj_2c_g_002f3214_tmp, value->f_38);
    }

  }
  return;
}
