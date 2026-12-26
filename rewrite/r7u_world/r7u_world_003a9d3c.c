/* GT PSP EBOOT 0x003a9d3c - leaf helper */
#include "r7u_world.h"

void r7u_world_003a9d3c(R7uObj_003a9d3c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be8e0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
