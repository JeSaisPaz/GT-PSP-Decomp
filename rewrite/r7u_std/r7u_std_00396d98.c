/* GT PSP EBOOT 0x00396d98 - leaf helper */
#include "r7u_std.h"

void r7u_std_00396d98(R7uObj_00396d98_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
