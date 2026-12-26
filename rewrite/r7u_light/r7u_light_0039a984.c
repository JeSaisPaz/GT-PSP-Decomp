/* GT PSP EBOOT 0x0039a984 - leaf helper */
#include "r7u_light.h"

void *r7u_light_0039a984(R7uObj_0039a984_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_0039a8d4();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
