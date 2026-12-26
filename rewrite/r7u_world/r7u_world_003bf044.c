/* GT PSP EBOOT 0x003bf044 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bf044(R7uObj_003bf044_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
