/* GT PSP EBOOT 0x0039a1f8 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039a1f8(R7uObj_0039a1f8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
