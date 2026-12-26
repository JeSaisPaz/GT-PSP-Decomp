/* GT PSP EBOOT 0x003b46e4 - leaf helper */
#include "r7u_world.h"

u32 r7u_world_003b46e4(R7uObj_003b46e4_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfa20);
  return r7u_callee_00304340(object);
}
