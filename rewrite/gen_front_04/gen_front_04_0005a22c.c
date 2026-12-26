/* GT PSP EBOOT 0x0005a22c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a22c(u32 value, u32 value2)
{
  void *handle;
  (void) value;
  handle = gen_callee_9e87df_000c7fd4();
  return (u8) (gen_callee_a03207_000c7430(handle, value2));
}
