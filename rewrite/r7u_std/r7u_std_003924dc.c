/* GT PSP EBOOT 0x003924dc - leaf helper */
#include "r7u_std.h"

void r7u_std_003924dc(R7uObj_003924dc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb988);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
