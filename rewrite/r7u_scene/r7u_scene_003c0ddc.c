/* GT PSP EBOOT 0x003c0ddc - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003c0ddc(R7uObj_003c0ddc_object *object, u32 value2)
{
  u32 tmp;
  tmp = r7u_callee_003c0d2c();
  object->f_0 = tmp;
  object->f_4 = value2;
  object->f_8 = 0;
  return gt_ptr_from_u32(tmp);
}
