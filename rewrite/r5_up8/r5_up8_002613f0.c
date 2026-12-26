/* GT PSP EBOOT 0x002613f0 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r5_up8_002613f0(u32 value, u32 value2)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0x1c);
  gen_callee_8625af_0026138c(handle, value, value2);
  return handle;
}
