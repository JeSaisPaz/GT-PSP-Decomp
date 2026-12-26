/* GT PSP EBOOT 0x003c072c - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c072c(R7uObj_003c072c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
