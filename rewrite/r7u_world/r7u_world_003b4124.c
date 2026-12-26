/* GT PSP EBOOT 0x003b4124 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4124(R7uObj_003b4124_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be128);
  GT_STORE_P(object->f_c , &r7u_ptr_004be170);
  GT_STORE_P(object->f_8 , &r7u_ptr_004be158);
  GT_STORE_P(object->f_4 , &r7u_ptr_004be140);
  return;
}
