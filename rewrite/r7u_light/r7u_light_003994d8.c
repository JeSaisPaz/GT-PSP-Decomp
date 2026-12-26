/* GT PSP EBOOT 0x003994d8 - leaf helper */
#include "r7u_light.h"

void r7u_light_003994d8(R7uObj_003994d8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
