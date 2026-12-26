/* GT PSP EBOOT 0x002404fc - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_002404fc(R4uObj_002404fc_object *object, u32 value2, u32 value3, u8 value4)
{
  r4u_callee_00272acc(object);
  object->f_1c = value4;
  GT_STORE_P(object->f_0 , r4u_tbl_004ba340);
  object->f_14 = value2;
  object->f_18 = value3;
  return;
}
