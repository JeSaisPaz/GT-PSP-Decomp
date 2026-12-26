/* GT PSP EBOOT 0x003a141c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a141c(R7uObj_003a141c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd4d8);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
