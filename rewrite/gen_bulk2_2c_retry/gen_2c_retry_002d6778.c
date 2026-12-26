/* GT PSP EBOOT 0x002d6778 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d6778(u32 value, s32 value2)
{
  GenObj_2c_retry_002d6778_tmp *entry;
  s32 offset;
  s32 offset2;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048cc74);
  if (entry == 0)
  {
    return 0;
  }
  offset = gen_callee_eb2aa7_002d6a90(value);
  if (value2 < offset)
  {
    if (value2 < 0)
    {
      value2 = 0;
      goto label_1;
    }
  }
  else
  {
    offset = gen_callee_eb2aa7_002d6a90(value);
    if (offset < 0)
    {
      value2 = 0;
      goto label_1;
    }
  }
  offset = gen_callee_eb2aa7_002d6a90(value);
  if (offset <= value2)
  {
    value2 = gen_callee_eb2aa7_002d6a90(value);
  }
  label_1:
  if (0 < value2)
  {
    gen_callee_c4e876_002e7808();
    offset2 = entry->f_2c;
    offset = entry->f_38 + value2;
    if (offset2 <= offset)
    {
      for (offset = offset - offset2; offset2 <= offset; offset = offset - offset2)
      {
      }

    }
    entry->f_38 = offset;
    entry->f_40 = entry->f_40 + value2;
    gen_callee_a1d391_002e782c();
  }

  return value2;
}
