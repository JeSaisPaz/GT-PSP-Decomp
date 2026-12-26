/* GT PSP EBOOT 0x003b80a0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b80a0(R7uObj_003b80a0_object *object)
{
  R7uObj_003b80a0_ptr *ptr;
  R7uObj_003b80a0_ptr *next;
  ptr = (R7uObj_003b80a0_ptr *) GT_LOAD_P(void, object->f_0);
  while (((void *) ptr) != ((void *) object))
  {
    next = (R7uObj_003b80a0_ptr *) GT_LOAD_P(void, ptr->f_0);
    r7u_callee3_00331254(ptr);
    ptr = next;
  }
}
