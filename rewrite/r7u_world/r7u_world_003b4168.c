/* GT PSP EBOOT 0x003b4168 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4168(R7uObj_003b4168_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf3c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
