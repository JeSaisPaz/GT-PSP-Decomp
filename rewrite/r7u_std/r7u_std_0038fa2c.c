/* GT PSP EBOOT 0x0038fa2c - leaf helper */
#include "r7u_std.h"

void *r7u_std_0038fa2c(R7uObj_0038fa2c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb758);
  return r7u_callee_0031bd74(object);
}
