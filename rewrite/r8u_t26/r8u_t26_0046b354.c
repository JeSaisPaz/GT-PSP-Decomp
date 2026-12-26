/* GT PSP EBOOT 0x0046b354 - leaf helper */
#include "r8u_t26.h"

u32 r8u_t26_0046b354(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  void *handle;
  s32 offset;
  void *handle2;
  u32 result;
  (void) value2;
  (void) value7;
  handle2 = 0;
  handle = gen_callee_00375794(4, 0);
  offset = gen_callee_00331fd8(handle, gen_arru8_004b1818);
  if (offset != 0)
  {
    offset = gen_callee_00331f60(handle);
    handle2 = gen_callee_0036061c(offset + 1);
    gen_callee_00377b6c(handle2, handle);
    gen_callee2_00375794(4, gen_arru8_004b1818);
  }
  result = gen_callee_00333640(value, value3, value8, value4, value5, value6);
  if (handle2 != 0)
  {
    gen_callee2_00375794(4, handle2);
    gen_callee2_00360654(handle2);
  }
  return result;
}
