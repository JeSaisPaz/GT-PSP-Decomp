/* GT PSP EBOOT 0x0007889c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_06_0007889c(u32 value)
{
  void *handle;
  handle = gen_callee_c32b8e_003274d8(0x10, value);
  gen_callee_e5cf48_00332018(handle, 0, value);
  return handle;
}
