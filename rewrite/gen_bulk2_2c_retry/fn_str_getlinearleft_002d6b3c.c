/* GT PSP EBOOT 0x002d6b3c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 fn_str_getlinearleft_002d6b3c(u32 value)
{
  GenObj_2c_retry_002d6b3c_tmp *entry;
  s32 state;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048cccc);
  state = 0;
  if (entry != 0)
  {
    state = entry->f_2c - entry->f_3c;
    if (entry->f_40 < state)
    {
      state = entry->f_40;
    }
  }
  return state;
}
