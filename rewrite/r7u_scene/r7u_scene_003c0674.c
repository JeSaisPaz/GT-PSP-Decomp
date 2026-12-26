/* GT PSP EBOOT 0x003c0674 - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003c0674(R7uObj_003c0674_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003c05c4();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
