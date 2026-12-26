/* GT PSP EBOOT 0x003a78f8 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a78f8(u32 value, R7uObj_003a78f8_object2 *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  if (object2->f_0 != 0)
  {
    r7u_callee_0008d650(object2);
  }
  r7u_callee_0008d014(((s32 *) object2) + 5);
  r7u_callee_0008b3e0(((s32 *) object2) + 2);
  r7u_callee2_00360654(object2);
  return;
}
