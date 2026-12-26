/* GT PSP EBOOT 0x003aa0bc - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa0bc(R7uObj_003aa0bc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bead8);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
