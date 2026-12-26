/* GT PSP EBOOT 0x003b592c - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b592c(R7uObj_003b592c_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003b5860();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
