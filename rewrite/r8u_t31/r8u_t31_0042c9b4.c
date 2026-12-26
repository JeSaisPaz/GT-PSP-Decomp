/* GT PSP EBOOT 0x0042c9b4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042c9b4(u32 *object, u32 value2, u32 value3, u32 value4)
{
  void *handle;
  handle = gen_callee_0042c8d4(value2, value3, value4);
  *object = R8U_A(handle);
  return;
}
