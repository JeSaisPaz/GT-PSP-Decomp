/* GT PSP EBOOT 0x002d6ebc - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_writeterm_002d6ebc(u32 value)
{
  GenObj_2c_retry_002d6ebc_tmp *entry;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048ccec);
  if (entry != 0)
  {
    entry->f_14 = 1;
  }
  return;
}
