/* GT PSP EBOOT 0x003c06c8 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c06c8_object *r7u_scene_003c06c8(R7uObj_003c06c8_object *object)
{
  R7uObj_003c06c8_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003c0674(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
