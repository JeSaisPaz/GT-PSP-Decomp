/* GT PSP EBOOT 0x003a8f28 - leaf helper */
#include "r7u_light.h"

void *r7u_light_003a8f28(R7uObj_003a8f28_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
