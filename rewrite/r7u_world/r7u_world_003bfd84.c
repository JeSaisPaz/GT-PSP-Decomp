/* GT PSP EBOOT 0x003bfd84 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bfd84(R7uObj_003bfd84_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf70);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
