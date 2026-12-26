/* GT PSP EBOOT 0x003aa018 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa018(R7uObj_003aa018_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bead8);
  return;
}
