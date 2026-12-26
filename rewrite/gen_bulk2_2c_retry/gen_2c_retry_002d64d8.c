/* GT PSP EBOOT 0x002d64d8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d64d8(u32 value)
{
  GenObj_2c_retry_002d64d8_tmp *entry;
  entry = gen_callee_04bcc4_002d5e74(value, gen_arru8_0048cc3c);
  if (entry != 0)
  {
    gen_callee_c4e876_002e7808();
    entry->f_10 = entry->f_10 + 1;
    gen_callee_a1d391_002e782c();
  }
  return (u8) (entry != 0);
}
