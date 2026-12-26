/* GT PSP EBOOT 0x0039740c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039740c(u32 value, R7uObj_0039740c_object2 *object2, R7uObj_0039740c_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  u32 tmp3;
  u32 tmp4;
  u32 tmp5;
  u32 tmp6;
  (void) value;
  tmp = object3->f_0;
  tmp2 = object3->f_4;
  tmp3 = object3->f_8;
  tmp4 = object3->f_c;
  tmp5 = object3->f_10;
  tmp6 = object3->f_14;
  object2->f_18 = object3->f_18;
  object2->f_0 = tmp;
  object2->f_4 = tmp2;
  object2->f_8 = tmp3;
  object2->f_c = tmp4;
  object2->f_10 = tmp5;
  object2->f_14 = tmp6;
  return;
}
