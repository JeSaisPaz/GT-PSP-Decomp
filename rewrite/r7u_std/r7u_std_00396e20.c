/* GT PSP EBOOT 0x00396e20 - leaf helper */
#include "r7u_std.h"

void r7u_std_00396e20(R7uObj_00396e20_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf08);
  r7u_callee_000788e8(((u32 *) object) + 1);
  GT_STORE_P(object->f_0 , &r7u_ptr_004d3118);
  r7u_callee2_00360654(object);
  return;
}
