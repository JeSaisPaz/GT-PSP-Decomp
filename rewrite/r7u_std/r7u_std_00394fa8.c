/* GT PSP EBOOT 0x00394fa8 - leaf helper */
#include "r7u_std.h"

void r7u_std_00394fa8(R7uObj_00394fa8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb488);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
