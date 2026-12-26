/* GT PSP EBOOT 0x0038a328 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038a328(R7uObj_0038a328_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb320);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
