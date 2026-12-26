/* GT PSP EBOOT 0x00261680 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r5_up9_00261680(float value)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0xc);
  gen_callee_c6cd71_00261658(value, handle);
  return handle;
}
