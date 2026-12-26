/* GT PSP EBOOT 0x003b7d1c - leaf helper */
#include "r7u_world.h"

void r7u_world_003b7d1c(R7uObj_003b7d1c_object *object)
{
  u8 byte;
  u8 buf[15];
  GT_STORE_P(object->f_0 , &r7u_ptr_004c00c0);
  r7u_callee_003b7838(object->f_10, object->f_14, buf);
  if (object->f_10 != 0)
  {
    r7u_callee2_00331254(object->f_10);
  }
  r7u_callee_003b7a34(object->f_4, object->f_8, &byte);
  if (object->f_4 != 0)
  {
    r7u_callee2_00331254(object->f_4);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004c0040);
  return;
}
