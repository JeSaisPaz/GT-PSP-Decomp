/* GT PSP EBOOT 0x003b5718 - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b5718(R7uObj_003b5718_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003b564c();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
