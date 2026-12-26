/* GT PSP EBOOT 0x003c76e8 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c76e8(R7uObj_003c76e8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
