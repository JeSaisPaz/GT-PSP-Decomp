/* GT PSP EBOOT 0x0038bf64 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038bf64(R7uObj_0038bf64_object *object)
{
  u8 buf[16];
  r7u_callee_0038be44(object->f_0, object->f_4, buf);
  if (object->f_0 != 0)
  {
    r7u_callee2_00331254(object->f_0);
  }
  return;
}
