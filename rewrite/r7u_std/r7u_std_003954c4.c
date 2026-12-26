/* GT PSP EBOOT 0x003954c4 - leaf helper */
#include "r7u_std.h"

void r7u_std_003954c4(R7uObj_003954c4_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb488);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
