/* GT PSP EBOOT 0x00260ca4 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260ca4(R4uObj_00260ca4_object *object, u32 value2)
{
  object->f_4_u8 = 0;
  object->f_8 = value2;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0 , r4u_tbl_004ce890);
  return;
}
