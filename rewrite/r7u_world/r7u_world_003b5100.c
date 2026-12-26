/* GT PSP EBOOT 0x003b5100 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5100(R7uObj_003b5100_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfbd0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
