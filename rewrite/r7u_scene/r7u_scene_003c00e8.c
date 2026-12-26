/* GT PSP EBOOT 0x003c00e8 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c00e8_object *r7u_scene_003c00e8(R7uObj_003c00e8_object *object)
{
  R7uObj_003c00e8_tmp *tmp;
  tmp = r7u_callee_0035e344(0x10);
  tmp->f_8 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003c0094(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
