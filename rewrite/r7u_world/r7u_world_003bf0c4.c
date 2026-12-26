/* GT PSP EBOOT 0x003bf0c4 - leaf helper */
#include "r7u_world.h"

R7uObj_003bf0c4_ptr *r7u_world_003bf0c4(s32 value)
{
  R7uObj_003bf0c4_ptr *ptr;
  ptr = (R7uObj_003bf0c4_ptr *) r7u_callee_0035e344(8);
  GT_STORE_P(ptr->f_0 , &r7u_ptr_004c0f50);
  r7u_callee_0047064c(((u32 *) ptr) + 1, value + 4);
  return ptr;
}
