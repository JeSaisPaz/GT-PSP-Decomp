/* GT PSP EBOOT 0x00470a68 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_00470a68(u32 *object, s32 value2, u32 value3)
{
  void *handle;
  s32 offset;
  offset = -1;
  if (value2 != 0)
  {
    offset = gen_callee3_00331f60(value2, 0xffffffff);
    offset = value2 + offset;
  }
  handle = gen_callee_0047088c(value2, offset, value3, value2);
  *object = R8U_A(handle);
  return handle;
}
