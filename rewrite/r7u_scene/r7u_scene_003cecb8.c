/* GT PSP EBOOT 0x003cecb8 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cecb8(R7uObj_003cecb8_object *object, s32 value2)
{
  if (object->f_0 == 0)
  {
    return;
  }
  object->f_0 = object->f_0 + value2;
  r7u_callee_000f7acc(object->f_0, value2, object, 0);
  return;
}
