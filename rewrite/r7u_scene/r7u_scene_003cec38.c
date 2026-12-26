/* GT PSP EBOOT 0x003cec38 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cec38(R7uObj_003cec38_object *object, s32 value2)
{
  if (object->f_0 != 0)
  {
    object->f_0 = object->f_0 + value2;
  }
  return;
}
