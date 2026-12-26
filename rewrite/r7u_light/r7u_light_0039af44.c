/* GT PSP EBOOT 0x0039af44 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039af44(R7uObj_0039af44_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf70);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
