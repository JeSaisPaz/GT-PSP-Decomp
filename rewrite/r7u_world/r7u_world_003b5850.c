/* GT PSP EBOOT 0x003b5850 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5850(R7uObj_003b5850_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
