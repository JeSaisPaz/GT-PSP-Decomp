/* GT PSP EBOOT 0x003b7cf8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b7cf8(R7uObj_003b7cf8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c00f8);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
