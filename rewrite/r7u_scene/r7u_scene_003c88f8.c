/* GT PSP EBOOT 0x003c88f8 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c88f8(R7uObj_003c88f8_object *object, u32 value2, u32 value3)
{
  u32 tmp;
  object->f_8 = value2;
  GT_STORE_P(object->f_0 , &r7u_ptr_004c08f0);
  object->f_c = value3;
  object->f_4 = 0;
  tmp = r7u_callee2_003b9034();
  r7u_callee_00314dc4(tmp, object);
  return;
}
