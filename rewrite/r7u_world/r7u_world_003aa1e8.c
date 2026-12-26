/* GT PSP EBOOT 0x003aa1e8 - leaf helper */
#include "r7u_world.h"

R7uObj_003aa1e8_ptr *r7u_world_003aa1e8(u32 value)
{
  R7uObj_003aa1e8_ptr *ptr;
  ptr = (R7uObj_003aa1e8_ptr *) r7u_callee_003273ec(0x4d8);
  r7u_callee_000a33e4(ptr);
  GT_STORE_P(ptr->f_0 , &r7u_ptr_004bebe8);
  r7u_callee_000a1450(ptr, value);
  return ptr;
}
