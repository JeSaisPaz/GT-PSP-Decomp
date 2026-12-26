/* GT PSP EBOOT 0x003b5364 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5364(R7uObj_003b5364_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfc40);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
