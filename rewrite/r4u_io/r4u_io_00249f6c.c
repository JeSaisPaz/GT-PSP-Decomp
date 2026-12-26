/* GT PSP EBOOT 0x00249f6c - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00249f6c(s32 *object, s32 *object2)
{
  s32 offset;
  u32 result;
  offset = *object;
  result = r4u_callee_00316c1c(object);
  *object2 = (*object) - offset;
  return result;
}
