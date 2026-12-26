/* GT PSP EBOOT 0x003a926c - leaf helper */
#include "r7u_world.h"

void *r7u_world_003a926c(R7uObj_003a926c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
