/* GT PSP EBOOT 0x003bf024 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bf024(R7uObj_003bf024_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
