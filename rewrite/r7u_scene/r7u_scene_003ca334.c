/* GT PSP EBOOT 0x003ca334 - leaf helper */
#include "r7u_scene.h"

R7uObj_003ca334_object *r7u_scene_003ca334(R7uObj_003ca334_object *object, R7uObj_003ca334_value2 *value2, s32 value3, s32 value4)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00399e60(object, (value3 + tmp) + (value4 * 4), 0);
  return object;
}
