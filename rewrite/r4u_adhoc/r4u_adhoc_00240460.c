/* GT PSP EBOOT 0x00240460 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240460(R4uObj_00240460_object *object)
{
  r4u_callee_00272acc(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004ba340);
  object->f_1c = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  return;
}
