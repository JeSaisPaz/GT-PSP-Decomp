/* GT PSP EBOOT 0x003ca1f4 - leaf helper */
#include "r7u_scene.h"

R7uObj_003ca1f4_object *r7u_scene_003ca1f4(R7uObj_003ca1f4_object *object, R7uObj_003ca1f4_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00399e60(object, value3 + tmp, 0);
  return object;
}
