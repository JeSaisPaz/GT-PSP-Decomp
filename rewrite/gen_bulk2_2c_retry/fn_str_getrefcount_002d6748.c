/* GT PSP EBOOT 0x002d6748 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 fn_str_getrefcount_002d6748(u32 value)
{
  GenObj_2c_retry_002d6748_tmp *entry;
  s32 word;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048cc68);
  word = 0;
  if (entry != 0)
  {
    word = (s32) entry->f_10;
  }
  return word;
}
