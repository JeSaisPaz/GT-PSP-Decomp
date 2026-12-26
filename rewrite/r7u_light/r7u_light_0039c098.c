/* GT PSP EBOOT 0x0039c098 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039c098(R7uObj_0039c098_object *object, u32 value2, u32 value3)
{
  u32 tmp;
  object->f_8 = value2;
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc218);
  object->f_c = value3;
  object->f_4 = 0;
  tmp = r7u_callee_0039a208();
  r7u_callee_00314dc4(tmp, object);
  return;
}
