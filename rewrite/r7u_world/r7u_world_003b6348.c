/* GT PSP EBOOT 0x003b6348 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b6348(R7uObj_003b6348_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfe08);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
