/* GT PSP EBOOT 0x002c6880 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c6880(u32 value, s32 value2, s32 value3, u32 value4, s32 *object5)
{
  u32 result;
  s32 offset;
  u32 result2;
  s32 offset2;
  (void) value;
  if (((-1) < value2) && (value3 != 0))
  {
    if (value4 == 0)
    {
      return 0x80001000;
    }
    offset2 = 0;
    if (object5 != 0)
    {
      do
      {
        result2 = 0x4000;
        if (value4 < 0x4001)
        {
          result2 = value4;
        }
        offset = sceIoRead(value2, value3, result2);
        value4 = value4 - offset;
        value3 = value3 + offset;
        if (offset == 0)
          break;
        if (offset < 0)
        {
          result = r5u_callee_002c6144(offset);
          *object5 = offset2;
          return result;
        }
        offset2 = offset2 + offset;
      }
      while (value4 != 0);
      *object5 = offset2;
      return 0;
    }
  }
  return 0x80001000;
}
