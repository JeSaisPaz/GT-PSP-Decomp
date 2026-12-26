/* GT PSP EBOOT 0x0014d280 - leaf helper */
#include "r3g_g.h"

u32 r3g_g_0014d280(u32 value, void *value2)
{
  u8 buf[32];
  u8 buf2[240];
  u8 buf3[256];
  r3g_callee_001542f8(buf);
  r3g_callee_00148460(buf3, value, 0, 0);
  r3g_callee_0014c77c(value, buf2, buf3, 0);
  return r3g_callee_0014d1bc(buf2, buf3, value2);
}
