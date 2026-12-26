/* GT PSP EBOOT 0x003c7098 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c7098_object *r7u_scene_003c7098(R7uObj_003c7098_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003c6f98(value3);
  if (tmp == 0)
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
    r7u_callee_003c1a08(object, tmp, 0);
  }
  return object;
}
