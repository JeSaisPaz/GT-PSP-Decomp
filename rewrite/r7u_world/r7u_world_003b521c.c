/* GT PSP EBOOT 0x003b521c - leaf helper */
#include "r7u_world.h"

void r7u_world_003b521c(R7uObj_003b521c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfc40);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
