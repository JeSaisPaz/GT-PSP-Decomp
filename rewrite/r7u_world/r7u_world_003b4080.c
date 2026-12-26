/* GT PSP EBOOT 0x003b4080 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4080(R7uObj_003b4080_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf200);
  return;
}
