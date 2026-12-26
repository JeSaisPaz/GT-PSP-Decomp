/* GT PSP EBOOT 0x002617e0 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r5_up9_002617e0(u32 value, u32 value2, u32 value3)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0x1c);
  gen_callee_b32005_0026176c(handle, value, value2, value3);
  return handle;
}
