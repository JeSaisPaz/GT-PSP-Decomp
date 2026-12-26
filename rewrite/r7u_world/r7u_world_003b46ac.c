/* GT PSP EBOOT 0x003b46ac - leaf helper */
#include "r7u_world.h"

void r7u_world_003b46ac(R7uObj_003b46ac_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf760);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
