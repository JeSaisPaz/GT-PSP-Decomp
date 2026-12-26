/* GT PSP EBOOT 0x0039b7dc - leaf helper */
#include "r7u_light.h"

void r7u_light_0039b7dc(R7uObj_0039b7dc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
