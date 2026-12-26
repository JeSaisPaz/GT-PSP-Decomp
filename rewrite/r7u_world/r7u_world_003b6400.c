/* GT PSP EBOOT 0x003b6400 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b6400(R7uObj_003b6400_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfe38);
  return;
}
