/* GT PSP EBOOT 0x003a92b0 - leaf helper */
#include "r7u_world.h"

void *r7u_world_003a92b0(R7uObj_003a92b0_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
