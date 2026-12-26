/* GT PSP EBOOT 0x00398f6c - leaf helper */
#include "r7u_light.h"

void *r7u_light_00398f6c(R7uObj_00398f6c_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_00398ebc();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
