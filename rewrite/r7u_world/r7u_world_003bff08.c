/* GT PSP EBOOT 0x003bff08 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bff08(R7uObj_003bff08_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf70);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
