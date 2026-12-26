/* GT PSP EBOOT 0x003995b4 - leaf helper */
#include "r7u_light.h"

void *r7u_light_003995b4(R7uObj_003995b4_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003994e8();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
