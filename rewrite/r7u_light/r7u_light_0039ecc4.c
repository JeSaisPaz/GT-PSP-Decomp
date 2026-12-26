/* GT PSP EBOOT 0x0039ecc4 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039ecc4(R7uObj_0039ecc4_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
