/* GT PSP EBOOT 0x003c1ec8 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c1ec8_object *r7u_scene_003c1ec8(R7uObj_003c1ec8_object *object, R7uObj_003c1ec8_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003c1e74(object, value3 + tmp, 0);
  return object;
}
