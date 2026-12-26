/* GT PSP EBOOT 0x00260d1c - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260d1c(R4uObj_00260d1c_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004cf638);
  return;
}
