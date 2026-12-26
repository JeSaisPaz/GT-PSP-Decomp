/* GT PSP EBOOT 0x00260e04 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260e04(R4uObj_00260e04_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004cf638);
  return;
}
