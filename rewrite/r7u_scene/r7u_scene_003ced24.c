/* GT PSP EBOOT 0x003ced24 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003ced24(R7uObj_003ced24_object *object, s32 value2)
{
  value2 = object->f_0 + value2;
  if (object->f_0 == 0)
  {
    return;
  }
  object->f_0 = value2;
  r7u_callee_00104f54(value2);
  return;
}
