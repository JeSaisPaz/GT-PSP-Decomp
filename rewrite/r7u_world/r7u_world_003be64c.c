/* GT PSP EBOOT 0x003be64c - leaf helper */
#include "r7u_world.h"

void r7u_world_003be64c(R7uObj_003be64c_object *object, u32 value2, u32 value3)
{
  u32 tmp;
  object->f_8 = value2;
  GT_STORE_P(object->f_0 , &r7u_ptr_004c04e8);
  object->f_c = value3;
  object->f_4 = 0;
  tmp = r7u_callee_003b9034();
  r7u_callee_00314dc4(tmp, object);
  return;
}
