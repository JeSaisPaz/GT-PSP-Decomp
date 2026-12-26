/* GT PSP EBOOT 0x0005a25c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a25c(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  void *handle;
  (void) value;
  handle = gen_callee_f2c458_000c6548();
  gen_callee_8fd8a5_000c57a4(handle, value2, value3);
  return;
}
