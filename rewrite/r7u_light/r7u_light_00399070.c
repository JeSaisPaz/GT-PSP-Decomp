/* GT PSP EBOOT 0x00399070 - leaf helper */
#include "r7u_light.h"

void r7u_light_00399070(R7uObj_00399070_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf88);
  return;
}
