/* GT PSP EBOOT 0x003bffe4 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003bffe4(void)
{
  s32 tmp;
  if ((r7u_data_00572160 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572160), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005724a4 , &r7u_data_0048647c);
    r7u_data_005724a0 = 0;
    r7u_data_005724a8 = 0;
    r7u_data_005724b0 = 0;
    r7u_data_005724c0 = 0;
    r7u_data_005724ac = 0;
    r7u_data_005724bc = 0;
    r7u_data_005724b8 = 0;
    r7u_data_005724c8 = 0;
    GT_STORE_P(r7u_ptr_0057249c , &r7u_ptr_004c1160);
    r7u_data_005724cc = 0;
    r7u_callee_00360494(&r7u_data_00572160);
  }
  return &r7u_ptr_0057249c;
}
