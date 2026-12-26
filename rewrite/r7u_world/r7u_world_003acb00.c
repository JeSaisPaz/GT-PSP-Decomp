/* GT PSP EBOOT 0x003acb00 - leaf helper */
#include "r7u_world.h"

void r7u_world_003acb00(R7uObj_003acb00_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bf030);
  return;
}
