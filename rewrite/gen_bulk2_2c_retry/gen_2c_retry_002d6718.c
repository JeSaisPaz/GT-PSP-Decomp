/* GT PSP EBOOT 0x002d6718 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d6718(u32 value)
{
  GenObj_2c_retry_002d6718_tmp *entry;
  u32 word;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048cc60);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_2c;
  }
  return word;
}
