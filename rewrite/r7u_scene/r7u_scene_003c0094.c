/* GT PSP EBOOT 0x003c0094 - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003c0094(R7uObj_003c0094_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003bffe4();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
