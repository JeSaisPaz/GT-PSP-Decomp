/* GT PSP EBOOT 0x003bf074 - leaf helper */
#include "r7u_world.h"

R7uObj_003bf074_ptr *r7u_world_003bf074(s32 value)
{
  R7uObj_003bf074_ptr *ptr;
  ptr = (R7uObj_003bf074_ptr *) r7u_callee_0035e344(8);
  GT_STORE_P(ptr->f_0 , &r7u_ptr_004c0f08);
  r7u_callee_0039032c(((u32 *) ptr) + 1, value + 4);
  return ptr;
}
