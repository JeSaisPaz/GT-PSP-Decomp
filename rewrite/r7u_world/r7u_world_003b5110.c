/* GT PSP EBOOT 0x003b5110 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5110(R7uObj_003b5110_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfb90);
  return;
}
