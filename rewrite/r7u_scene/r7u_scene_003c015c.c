/* GT PSP EBOOT 0x003c015c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c015c(void)
{
  s32 tmp;
  if ((r7u_data_00572168 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572168), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005724d8 , &r7u_data_0048647c);
    r7u_data_005724d4 = 0;
    r7u_data_005724dc = 0;
    r7u_data_005724e4 = 0;
    r7u_data_005724f4 = 0;
    r7u_data_005724e0 = 0;
    r7u_data_005724f0 = 0;
    r7u_data_005724ec = 0;
    r7u_data_005724fc = 0;
    GT_STORE_P(r7u_ptr_005724d0 , &r7u_ptr_004c1118);
    r7u_data_00572500 = 0;
    r7u_callee_00360494(&r7u_data_00572168);
  }
  return &r7u_ptr_005724d0;
}
