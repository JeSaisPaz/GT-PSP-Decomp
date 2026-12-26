/* GT PSP EBOOT 0x003ced00 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003ced00(R7uObj_003ced00_object *object, s32 value2)
{
  value2 = object->f_0 + value2;
  if (object->f_0 == 0)
  {
    return;
  }
  object->f_0 = value2;
  r7u_callee_000ff958(value2);
  return;
}
