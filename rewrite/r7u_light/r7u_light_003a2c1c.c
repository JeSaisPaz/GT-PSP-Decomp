/* GT PSP EBOOT 0x003a2c1c - leaf helper */
#include "r7u_light.h"

void *r7u_light_003a2c1c(R7uObj_003a2c1c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
