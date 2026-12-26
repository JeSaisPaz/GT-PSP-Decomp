/* GT PSP EBOOT 0x00257ad8 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_00257ad8(R4uObj_00257ad8_object *object, void *value2)
{
  if (value2 != 0)
  {
    r4u_callee2_00257a28(value2);
  }
  if (GT_LOAD_P(void, object->f_0) != 0)
  {
    r4u_callee_00257970(GT_LOAD_P(void, object->f_0));
  }
  GT_STORE_P(object->f_0 , value2);
  return;
}
