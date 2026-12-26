/* GT PSP EBOOT 0x003a617c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a617c(R7uObj_003a617c_object *object)
{
  u8 buf[16];
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd950);
  GT_STORE_P(object->f_8 , &r7u_ptr_004bd98c);
  r7u_callee_0038a594(object->f_c, object->f_10, buf);
  if (object->f_c != 0)
  {
    r7u_callee_00331254(object->f_c);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb518);
  GT_STORE_P(object->f_8 , &r7u_ptr_004bb578);
  return;
}
