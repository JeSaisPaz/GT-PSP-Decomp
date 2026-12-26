/* GT PSP EBOOT 0x003aa1b8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa1b8(R7uObj_003aa1b8_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bebe8);
  r7u_callee_000a132c(object);
  return;
}
