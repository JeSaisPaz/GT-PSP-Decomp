/* GT PSP EBOOT 0x0025983c - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025983c(R4uObj_0025983c_object *object, R4uObj_0025983c_value2 *value2)
{
  u32 word;
  r4u_callee_002742d8(object, value2);
  word = value2->f_1c;
  object->f_18 = value2->f_18;
  object->f_1c = word;
  GT_STORE_P(object->f_0 , r4u_tbl_004b4688);
  return;
}
