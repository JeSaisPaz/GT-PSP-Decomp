/* GT PSP EBOOT 0x003a1e9c - leaf helper */
#include "p2r9g_b14_00.h"
s32 p2r9g_p2r9g_b14_00_003a1e9c(Arg0Object_5c4f79 *value)
{
  s32 result;
  if ((value->s32_14 << 0x1e) < 0)
  {
    return (s32) ((__INTPTR_TYPE__) (((void *) value) + 4));
  }
  result = FUN_002f4738();
  return result;
}
