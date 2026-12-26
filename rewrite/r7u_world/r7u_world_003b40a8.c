/* GT PSP EBOOT 0x003b40a8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b40a8(R7uObj_003b40a8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be128);
  GT_STORE_P(object->f_c , &r7u_ptr_004be170);
  GT_STORE_P(object->f_8 , &r7u_ptr_004be158);
  GT_STORE_P(object->f_4 , &r7u_ptr_004be140);
  r7u_callee_00360654(gt_u32_from_ptr(object));
}
