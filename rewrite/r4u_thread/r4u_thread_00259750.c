/* GT PSP EBOOT 0x00259750 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259750(R4uObj_00259750_object *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  r4u_callee_00272acc(object);
  object->f_18 = value3;
  object->f_1c = value4;
  GT_STORE_P(object->f_0 , r4u_tbl_004b4688);
  return;
}
