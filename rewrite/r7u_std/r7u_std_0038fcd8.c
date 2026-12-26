/* GT PSP EBOOT 0x0038fcd8 - leaf helper */
#include "r7u_std.h"

void *r7u_std_0038fcd8(R7uObj_0038fcd8_object *object, s32 value2, u32 value3)
{
  u32 tmp;
  s32 tmp2;
  tmp2 = -1;
  if (value2 != 0)
  {
    tmp2 = r7u_callee_00331f60(value2, 0xffffffff);
    tmp2 = value2 + tmp2;
  }
  tmp = r7u_callee_0038fc20(value2, tmp2, value3, value2);
  object->f_0 = tmp;
  return gt_ptr_from_u32(tmp);
}
