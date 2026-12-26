/* GT PSP EBOOT 0x00259684 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259684(R4uObj_00259684_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004ce578);
  if (GT_LOAD_P(void, object->f_10) != 0)
  {
    r4u_callee_00257930(GT_LOAD_P(void, object->f_10));
  }
  r4u_callee_00265d68(((void *) object) + 0xc);
  r4u_callee_00257b5c(object);
  return;
}
