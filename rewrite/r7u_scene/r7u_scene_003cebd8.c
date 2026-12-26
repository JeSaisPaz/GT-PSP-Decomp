/* GT PSP EBOOT 0x003cebd8 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cebd8(R7uObj_003cebd8_object *object, s32 value2)
{
  if (object->f_0 != 0)
  {
    object->f_0 = object->f_0 + value2;
  }
  return;
}
