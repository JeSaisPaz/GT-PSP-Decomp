/* GT PSP EBOOT 0x00389b44 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_00389b44(void)
{
  s32 tmp;
  if ((r7u_data_00571190 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571190), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571198 , &r7u_ptr_004bac08);
    r7u_callee_00360494(&r7u_data_00571190);
  }
  return &r7u_ptr_00571198;
}
