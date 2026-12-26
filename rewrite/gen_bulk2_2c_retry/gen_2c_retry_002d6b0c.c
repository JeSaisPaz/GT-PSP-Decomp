/* GT PSP EBOOT 0x002d6b0c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d6b0c(u32 value)
{
  GenObj_2c_retry_002d6b0c_tmp *entry;
  u32 word;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048ccc4);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_40;
  }
  return word;
}
