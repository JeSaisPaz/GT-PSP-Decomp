/* GT PSP EBOOT 0x003c0d2c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c0d2c(void)
{
  s32 tmp;
  if ((r7u_data_005721a8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721a8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572678 , &r7u_data_0048647c);
    r7u_data_00572674 = 0;
    r7u_data_0057267c = 0;
    r7u_data_00572684 = 0;
    r7u_data_00572694 = 0;
    r7u_data_00572680 = 0;
    r7u_data_00572690 = 0;
    r7u_data_0057268c = 0;
    r7u_data_0057269c = 0;
    GT_STORE_P(r7u_ptr_00572670 , &r7u_ptr_004c0ed8);
    r7u_data_005726a0 = 0;
    r7u_callee_00360494(&r7u_data_005721a8);
  }
  return &r7u_ptr_00572670;
}
