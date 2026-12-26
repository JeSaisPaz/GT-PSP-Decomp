/* GT PSP EBOOT 0x003aac04 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aac04(R7uObj_003aac04_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be158);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
