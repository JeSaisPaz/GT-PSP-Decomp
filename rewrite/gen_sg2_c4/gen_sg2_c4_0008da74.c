/* GT PSP EBOOT 0x0008da74 - leaf helper */
#include "gen_sg2_c4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c4_0008da74(GenObj_sg2_c4_arg0_c6ccdd *value, s32 value2, u32 value3)
{
  u32 offset;
  GenObj_sg2_c4_0008da74_tmp2 *entry;
  s32 count;
  void *handle;
  s32 offset2;
  if (value2 != 0)
  {
    value->f_2c = value2;
    offset2 = 0;
    offset = (value3 / 3) & 0xfffffff0;
    value->f_34 = (offset + value2) + offset;
    value->f_40 = offset;
    value->f_3c = offset;
    value->f_38 = offset;
    value->f_30 = value2 + offset;
    handle = GT_LOAD_P(void, value->f_44);
    entry = (void *) value;
    while (1)
    {
      offset2 = offset2 + 1;
      gen_callee_84403f_0008b53c(handle, entry->f_2c, entry->f_38);
      if (offset2 == 3)
        break;
      handle = GT_LOAD_P(void, entry->f_48);
      entry = ((void *) entry) + 4;
    }

  }
  value->f_74 = 1;
  value->f_70 = 0;
  value->f_6b = 0;
  value->f_6c = 0;
  gen_callee_622910_0008d460(value);
  for (count = 2; count != 0; count = count + (-1))
  {
  }

  return;
}
