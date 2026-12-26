/* GT PSP EBOOT 0x0015e5e0 - leaf helper */
#include "r3g_g.h"

u32 r3g_g_0015e5e0(s32 value, u32 value2, u32 value3)
{
  u32 tmp;
  r3g_callee_00330888(value + 0x40);
  tmp = r3g_callee_003e00ac(value + 8, value2, value3);
  r3g_callee_00330b24(value + 0x40);
  return tmp;
}
