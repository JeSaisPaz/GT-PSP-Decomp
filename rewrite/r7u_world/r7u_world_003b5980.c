/* GT PSP EBOOT 0x003b5980 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5980(R7uObj_003b5980_object *object, u32 value2, u32 value3)
{
  u32 tmp;
  object->f_8 = value2;
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfce0);
  object->f_c = value3;
  object->f_4 = 0;
  tmp = r7u_callee_003b5860();
  r7u_callee_00314dc4(tmp, object);
  return;
}
