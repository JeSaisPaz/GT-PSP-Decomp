/* GT PSP EBOOT 0x003a0a38 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a0a38(R7uObj_003a0a38_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd238);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
