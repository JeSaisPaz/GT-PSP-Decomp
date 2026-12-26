/* GT PSP EBOOT 0x003d1b54 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003d1b54(s32 value, R7uObj_003d1b54_object2 *object2)
{
  if (object2->f_0 != 0)
  {
    object2->f_0 = object2->f_0 + value;
  }
  return;
}
