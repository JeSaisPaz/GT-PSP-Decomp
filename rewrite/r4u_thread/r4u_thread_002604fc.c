/* GT PSP EBOOT 0x002604fc - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002604fc(R4uObj_002604fc_object *object, u8 value2, void *value3)
{
  object->f_4_u8 = value2;
  GT_STORE_P(object->f_0 , r4u_tbl_004ce868);
  object->f_4 = object->f_4 & 0xff;
  r4u_callee_0026572c(((void *) object) + 8, value3);
  return;
}
