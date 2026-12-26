/* GT PSP EBOOT 0x003aa100 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa100(R7uObj_003aa100_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bec18);
  return;
}
