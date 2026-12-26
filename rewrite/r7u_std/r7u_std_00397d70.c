/* GT PSP EBOOT 0x00397d70 - leaf helper */
#include "r7u_std.h"

void *r7u_std_00397d70(R7uObj_00397d70_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_00397cb8();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
