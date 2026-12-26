/* GT PSP EBOOT 0x00260e60 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260e60(R4uObj_00260e60_object *object, void *object2)
{
  object->f_4_u8 = 3;
  GT_STORE_P(object->f_0 , r4u_tbl_004ce908);
  object->f_4 = object->f_4 & 0xff;
  r4u_callee_00271d04(((void *) object) + 8, object2);
  return;
}
