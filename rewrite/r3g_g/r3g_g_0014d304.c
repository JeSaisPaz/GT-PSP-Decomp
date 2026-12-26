/* GT PSP EBOOT 0x0014d304 - leaf helper */
#include "r3g_g.h"

s32 r3g_g_0014d304(u32 value, void *value2, R4uObj_0014d304_object3 *object3, u8 *object4)
{
  float fval;
  float fval2;
  u8 buf[32];
  u8 buf2[240];
  u8 buf3[256];
  if (object4 == 0)
  {
    object4 = buf;
  }
  r3g_callee_001542f8(buf);
  r3g_callee_00148460(buf3, value, 0, 0);
  r3g_callee_0014c77c(value, buf2, buf3, 0);
  r3g_callee_00148a04(buf3, object3, object4);
  r3g_callee_0014d1bc(buf2, buf3, value2);
  fval2 = object3->f_0;
  fval = (float) r3g_callee_00143a30(buf2);
  object3->f_0 = fval2 + fval;
  return (s32) (fval2 + fval);
}
