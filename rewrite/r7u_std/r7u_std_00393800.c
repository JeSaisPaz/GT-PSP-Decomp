/* GT PSP EBOOT 0x00393800 - leaf helper */
#include "r7u_std.h"

void r7u_std_00393800(R7uObj_00393800_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbad8);
  return;
}
