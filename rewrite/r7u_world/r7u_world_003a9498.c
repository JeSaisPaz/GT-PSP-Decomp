/* GT PSP EBOOT 0x003a9498 - leaf helper */
#include "r7u_world.h"

void r7u_world_003a9498(R7uObj_003a9498_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be578);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
