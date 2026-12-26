/* GT PSP EBOOT 0x003ceb48 - leaf helper */
#include "r7u_scene.h"

R7uObj_003ceb48_object *r7u_scene_003ceb48(R7uObj_003ceb48_object *object, u32 value2)
{
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003ceb14(object, value2, 0);
  return object;
}
