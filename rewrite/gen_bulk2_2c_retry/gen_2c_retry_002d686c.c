/* GT PSP EBOOT 0x002d686c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d686c(u32 value, s32 value2)
{
  GenObj_2c_retry_002d686c_tmp *entry;
  s32 offset;
  s32 offset2;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048cc7c);
  if (entry == 0)
  {
    return 0;
  }
  offset = gen_callee_8a0571_002d6b0c(value);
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
    offset = gen_callee_8a0571_002d6b0c(value);
    if (offset < 0)
    {
      value2 = 0;
      goto label_1;
    }
  }
  offset = gen_callee_8a0571_002d6b0c(value);
  if (offset <= value2)
  {
    value2 = gen_callee_8a0571_002d6b0c(value);
  }
  label_1:
  if (0 < value2)
  {
    gen_callee_c4e876_002e7808();
    offset2 = entry->f_2c;
    offset = entry->f_3c + value2;
    if (offset2 <= offset)
    {
      for (offset = offset - offset2; offset2 <= offset; offset = offset - offset2)
      {
      }

    }
    entry->f_3c = offset;
    entry->f_40 = entry->f_40 - value2;
    gen_callee_a1d391_002e782c();
  }

  gen_callee_f33b37_002d703c(entry);
  return value2;
}
