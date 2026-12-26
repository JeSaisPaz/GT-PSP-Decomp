/* GT PSP EBOOT 0x003b45d0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b45d0(R7uObj_003b45d0_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf760);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
