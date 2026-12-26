/* GT PSP EBOOT 0x002c253c - leaf helper */
#include "r5u_core.h"

void r5u_core_002c253c(R5uObj_002c253c_object *object)
{
  r5u_callee_002c0ed4(0.0f, object);
  r5u_callee_002c1014(object);
  object->f_0 = 0;
  object->f_4 = 0;
  r5u_callee_00438c54(((void *) object) + 0x25c0);
  r5u_callee_002c24fc(((void *) object) + 0x460);
  r5u_callee_00324be0(((void *) object) + 0x30);
  r5u_callee_00324dc4(((void *) object) + 8);
  return;
}
