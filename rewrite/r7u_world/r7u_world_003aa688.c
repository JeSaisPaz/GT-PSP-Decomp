/* GT PSP EBOOT 0x003aa688 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa688(R7uObj_003aa688_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb428);
  GT_STORE_P(object->f_c , &r7u_ptr_004be760);
  return;
}
