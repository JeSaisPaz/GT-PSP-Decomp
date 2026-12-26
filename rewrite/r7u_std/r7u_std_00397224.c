/* GT PSP EBOOT 0x00397224 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397224(u32 value, R7uObj_00397224_object2 *object2, R7uObj_00397224_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  (void) value;
  tmp = object3->f_4;
  tmp2 = object3->f_8;
  object2->f_0 = object3->f_0;
  object2->f_4 = tmp;
  object2->f_8 = tmp2;
  object2->f_c = object3->f_c;
  return;
}
