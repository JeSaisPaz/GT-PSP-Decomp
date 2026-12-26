/* GT PSP EBOOT 0x002579ec - leaf helper */
#include "r4u_rest.h"

void r4u_rest_002579ec(R4uObj_002579ec_object *object)
{
  if (GT_LOAD_P(void, object->f_0) == 0)
  {
    return;
  }
  r4u_callee_00257970(GT_LOAD_P(void, object->f_0));
  return;
}
