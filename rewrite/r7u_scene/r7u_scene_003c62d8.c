/* GT PSP EBOOT 0x003c62d8 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c62d8_object *r7u_scene_003c62d8(R7uObj_003c62d8_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003c61d8(value3);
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
    r7u_callee2_003c0384(object, tmp, 0);
  }
  return object;
}
