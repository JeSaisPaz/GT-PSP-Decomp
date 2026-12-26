/* GT PSP EBOOT 0x0005a298 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a298(u32 value, u32 value2)
{
  void *handle;
  (void) value;
  handle = gen_callee_f2c458_000c6548();
  return (u8) (gen_callee_77e231_000c57b4(handle, value2));
}
