/* GT PSP EBOOT 0x003cec20 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cec20(R7uObj_003cec20_object *object, s32 value2)
{
  if (object->f_0 != 0)
  {
    object->f_0 = object->f_0 + value2;
  }
  return;
}
