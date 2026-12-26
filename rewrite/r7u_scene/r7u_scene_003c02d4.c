/* GT PSP EBOOT 0x003c02d4 - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c02d4(void)
{
  s32 tmp;
  if ((r7u_data_00572170 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572170), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057250c , &r7u_data_0048647c);
    r7u_data_00572508 = 0;
    r7u_data_00572510 = 0;
    r7u_data_00572518 = 0;
    r7u_data_00572528 = 0;
    r7u_data_00572514 = 0;
    r7u_data_00572524 = 0;
    r7u_data_00572520 = 0;
    r7u_data_00572530 = 0;
    GT_STORE_P(r7u_ptr_00572504 , &r7u_ptr_004c10d0);
    r7u_data_00572534 = 0;
    r7u_callee_00360494(&r7u_data_00572170);
  }
  return &r7u_ptr_00572504;
}
