/* GT PSP EBOOT 0x0005a1f0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a1f0(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  void *handle;
  (void) value;
  handle = gen_callee_9e87df_000c7fd4();
  gen_callee_11b2b3_000c7414(handle, value2, value3);
  return;
}
