/* GT PSP EBOOT 0x003acb70 - leaf helper */
#include "r7u_world.h"

void r7u_world_003acb70(R7uObj_003acb70_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf030);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
