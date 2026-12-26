/* GT PSP EBOOT 0x00260d64 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260d64(R4uObj_00260d64_object *object)
{
  object->f_4_u8 = 1;
  GT_STORE_P(object->f_0 , r4u_tbl_004ce8b8);
  object->f_4 = object->f_4 & 0xff;
  return;
}
