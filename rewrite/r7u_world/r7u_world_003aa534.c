/* GT PSP EBOOT 0x003aa534 - leaf helper */
#include "r7u_world.h"

void r7u_world_003aa534(R7uObj_003aa534_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be790);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
