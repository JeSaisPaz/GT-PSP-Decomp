/* GT PSP EBOOT 0x00397594 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397594(u32 value, R7uObj_00397594_object2 *object2, R7uObj_00397594_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  (void) value;
  tmp = object3->f_0;
  tmp2 = object3->f_4;
  object2->f_8 = object3->f_8;
  object2->f_0 = tmp;
  object2->f_4 = tmp2;
  return;
}
