/* GT PSP EBOOT 0x003b8fa0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8fa0(R7uObj_003b8fa0_object *object)
{
  if (GT_LOAD_P(void, object->f_0) == 0)
  {
    return;
  }
  r7u_callee_00330b24(GT_LOAD_P(void, object->f_0) + 0x6c);
  return;
}
