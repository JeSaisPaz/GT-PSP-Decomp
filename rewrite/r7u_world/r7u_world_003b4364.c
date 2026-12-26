/* GT PSP EBOOT 0x003b4364 - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b4364(R7uObj_003b4364_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
