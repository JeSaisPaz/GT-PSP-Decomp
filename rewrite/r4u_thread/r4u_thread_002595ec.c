/* GT PSP EBOOT 0x002595ec - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002595ec(R4uObj_002595ec_object *object, void *value2)
{
  r4u_callee_00257828(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004ce578);
  r4u_callee_0026572c(((void *) object) + 0xc, value2);
  object->f_10 = 0;
  return;
}
