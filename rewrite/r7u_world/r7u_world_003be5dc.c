/* GT PSP EBOOT 0x003be5dc - leaf helper */
#include "r7u_world.h"

void r7u_world_003be5dc(R7uObj_003be5dc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bc0c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
