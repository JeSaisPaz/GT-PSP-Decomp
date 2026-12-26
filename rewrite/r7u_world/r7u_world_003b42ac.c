/* GT PSP EBOOT 0x003b42ac - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b42ac(R7uObj_003b42ac_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
