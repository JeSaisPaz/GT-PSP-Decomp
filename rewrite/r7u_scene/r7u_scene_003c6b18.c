/* GT PSP EBOOT 0x003c6b18 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c6b18_object *r7u_scene_003c6b18(R7uObj_003c6b18_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003c6a18(value3);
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
    r7u_callee2_003c0c54(object, tmp, 0);
  }
  return object;
}
