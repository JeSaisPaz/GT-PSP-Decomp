/* GT PSP EBOOT 0x003b8034 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8034(R7uObj_003b8034_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c0338);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
