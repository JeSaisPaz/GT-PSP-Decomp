/* GT PSP EBOOT 0x003a1748 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a1748(R7uObj_003a1748_object *object)
{
  u8 buf[16];
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd488);
  r7u_callee_00396574(object->f_50, object->f_54, buf);
  if (object->f_50 != 0)
  {
    r7u_callee_00331254(object->f_50);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd238);
  r7u_callee2_00360654(object);
  return;
}
