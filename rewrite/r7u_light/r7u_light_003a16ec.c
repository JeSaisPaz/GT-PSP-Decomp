/* GT PSP EBOOT 0x003a16ec - leaf helper */
#include "r7u_light.h"

void r7u_light_003a16ec(R7uObj_003a16ec_object *object)
{
  u8 buf[16];
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd488);
  r7u_callee_00396574(object->f_50, object->f_54, buf);
  if (object->f_50 != 0)
  {
    r7u_callee_00331254(object->f_50);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd238);
  return;
}
