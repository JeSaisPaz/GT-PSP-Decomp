/* GT PSP EBOOT 0x003aa4ec - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa4ec(R7uObj_003aa4ec_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb428);
  GT_STORE_P(object->f_14 , &r7u_ptr_004be760);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
