/* GT PSP EBOOT 0x00260c38 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260c38(R4uObj_00260c38_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004ce868);
  r4u_callee_00265d68(((void *) object) + 8);
  GT_STORE_P(object->f_0 , r4u_tbl_004cf638);
  r4u_callee3_00331254(object, 0xc);
  return;
}
