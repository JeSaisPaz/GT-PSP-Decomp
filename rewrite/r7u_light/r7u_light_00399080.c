/* GT PSP EBOOT 0x00399080 - leaf helper */
#include "r7u_light.h"

void r7u_light_00399080(R7uObj_00399080_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
