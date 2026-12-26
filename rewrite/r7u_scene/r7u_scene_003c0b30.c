/* GT PSP EBOOT 0x003c0b30 - leaf helper */
#include "r7u_scene.h"

R7uObj_003c0b30_object *r7u_scene_003c0b30(R7uObj_003c0b30_object *object)
{
  R7uObj_003c0b30_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003c0adc(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
