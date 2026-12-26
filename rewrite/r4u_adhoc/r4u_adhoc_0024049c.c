/* GT PSP EBOOT 0x0024049c - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_0024049c(R4uObj_0024049c_object *object, u32 value2, u32 value3, u8 value4)
{
  r4u_callee_00272acc(object);
  object->f_1c = value4;
  GT_STORE_P(object->f_0 , r4u_tbl_004ba340);
  object->f_14 = value2;
  object->f_18 = value3;
  return;
}
