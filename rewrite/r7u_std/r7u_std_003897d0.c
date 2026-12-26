/* GT PSP EBOOT 0x003897d0 - leaf helper */
#include "r7u_std.h"

void *r7u_std_003897d0(void *value, void *object2)
{
  (void) object2;
  u8 buf[16];
  r7u_callee_00257a78(buf, object2);
  r7u_callee2_00257a78(value, buf);
  r7u_callee_002579ec(buf);
  return value;
}
