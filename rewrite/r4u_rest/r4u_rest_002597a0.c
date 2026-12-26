/* GT PSP EBOOT 0x002597a0 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_002597a0(R4uObj_002597a0_object *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  r4u_callee_00272acc(object);
  object->f_18 = value3;
  object->f_1c = value4;
  GT_STORE_P(object->f_0 , r4u_tbl_004b4688);
  return;
}
