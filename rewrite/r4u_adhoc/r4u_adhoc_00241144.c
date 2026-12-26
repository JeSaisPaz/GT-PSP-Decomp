/* GT PSP EBOOT 0x00241144 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00241144(R4uObj_00241144_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004ba340);
  r4u_callee_0024055c(object);
  r4u_callee_002740b0(object);
  r4u_callee3_00331254(object, 0x20, 4);
  return;
}
