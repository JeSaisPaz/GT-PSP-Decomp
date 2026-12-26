/* GT PSP EBOOT 0x003d1af4 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003d1af4(s32 value, R7uObj_003d1af4_object2 *object2)
{
  if (object2->f_0 != 0)
  {
    object2->f_0 = object2->f_0 + value;
  }
  return;
}
