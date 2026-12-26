/* GT PSP EBOOT 0x003a8f6c - leaf helper */
#include "r7u_light.h"

void *r7u_light_003a8f6c(R7uObj_003a8f6c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
