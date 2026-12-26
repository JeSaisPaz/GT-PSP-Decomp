/* GT PSP EBOOT 0x002593c4 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002593c4(R4uObj_002593c4_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004c7870);
  r4u_callee_00265d68(((void *) object) + 0x14);
  r4u_callee_002740b0(object);
  r4u_callee_00331254(object, 0x18, 4);
  return;
}
