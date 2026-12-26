/* GT PSP EBOOT 0x00391784 - leaf helper */
#include "r7u_std.h"

void *r7u_std_00391784(R7uObj_00391784_object *object, u32 value2, u32 value3, u32 value4)
{
  u32 tmp;
  tmp = r7u_callee_003916d8(value2, value3, value4);
  object->f_0 = tmp;
  return gt_ptr_from_u32(tmp);
}
