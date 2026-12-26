/* GT PSP EBOOT 0x002d6a90 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d6a90(u32 value)
{
  GenObj_2c_retry_002d6a90_tmp *entry;
  s32 word;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048ccac);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_2c - entry->f_40;
  }
  return word;
}
