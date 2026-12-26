/* GT PSP EBOOT 0x003cec68 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cec68(R7uObj_003cec68_object *object, s32 value2)
{
  value2 = object->f_0 + value2;
  if (object->f_0 == 0)
  {
    return;
  }
  object->f_0 = value2;
  r7u_callee_002f58f0(value2, 0);
  return;
}
