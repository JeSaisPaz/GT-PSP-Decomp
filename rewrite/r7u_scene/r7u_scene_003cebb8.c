/* GT PSP EBOOT 0x003cebb8 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cebb8(R7uObj_003cebb8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c0358);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
