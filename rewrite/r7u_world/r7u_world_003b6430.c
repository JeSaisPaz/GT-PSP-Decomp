/* GT PSP EBOOT 0x003b6430 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b6430(u32 value, R7uObj_003b6430_object2 *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_STORE_P(object2->f_810 , &r7u_ptr_004bfe08);
  GT_STORE_P(object2->f_0 , &r7u_ptr_004bfbd0);
  GT_STORE_P(object2->f_408 , &r7u_ptr_004bfbd0);
  r7u_callee3_00360654(object2);
  return;
}
