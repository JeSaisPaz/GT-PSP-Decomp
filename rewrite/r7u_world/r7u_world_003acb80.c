/* GT PSP EBOOT 0x003acb80 - leaf helper */
#include "r7u_world.h"

void r7u_world_003acb80(R7uObj_003acb80_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf030);
  return;
}
