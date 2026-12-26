/* GT PSP EBOOT 0x003cecdc - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cecdc(R7uObj_003cecdc_object *object, s32 value2)
{
  value2 = object->f_0 + value2;
  if (object->f_0 == 0)
  {
    return;
  }
  object->f_0 = value2;
  r7u_callee_00105cb4(value2);
  return;
}
