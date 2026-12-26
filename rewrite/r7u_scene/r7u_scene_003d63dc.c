/* GT PSP EBOOT 0x003d63dc - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003d63dc(R7uObj_003d63dc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c1678);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
