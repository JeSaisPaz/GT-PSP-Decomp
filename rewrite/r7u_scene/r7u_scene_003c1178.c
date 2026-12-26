/* GT PSP EBOOT 0x003c1178 - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003c1178(R7uObj_003c1178_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003c10ac();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
