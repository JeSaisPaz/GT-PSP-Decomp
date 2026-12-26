/* GT PSP EBOOT 0x0039bf6c - leaf helper */
#include "r7u_light.h"

void r7u_light_0039bf6c(R7uObj_0039bf6c_object *object, u32 value2, u32 value3)
{
  u32 tmp;
  object->f_8 = value2;
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc810);
  object->f_c = value3;
  object->f_4 = 0;
  tmp = r7u_callee_00399714();
  r7u_callee_00314dc4(tmp, object);
  return;
}
