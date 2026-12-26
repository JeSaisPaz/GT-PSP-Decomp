/* GT PSP EBOOT 0x003bf660 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bf660(R7uObj_003bf660_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf70);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
