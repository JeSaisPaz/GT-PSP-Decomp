/* GT PSP EBOOT 0x003b95d0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b95d0(R7uObj_003b95d0_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb518);
  GT_STORE_P(object->f_c , &r7u_ptr_004bb560);
  GT_STORE_P(object->f_8 , &r7u_ptr_004bb548);
  r7u_callee_00360654(gt_u32_from_ptr(object));
}
