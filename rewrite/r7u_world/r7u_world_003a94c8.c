/* GT PSP EBOOT 0x003a94c8 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003a94c8(void)
{
  s32 tmp;
  if ((r7u_data_00571f08 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571f08), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571f10 , &r7u_ptr_004be560);
    r7u_callee_00360494(&r7u_data_00571f08);
  }
  return &r7u_ptr_00571f10;
}
