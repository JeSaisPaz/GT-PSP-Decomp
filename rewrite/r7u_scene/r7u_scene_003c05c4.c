/* GT PSP EBOOT 0x003c05c4 - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c05c4(void)
{
  s32 tmp;
  if ((r7u_data_00572180 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572180), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572574 , &r7u_data_0048647c);
    r7u_data_00572570 = 0;
    r7u_data_00572578 = 0;
    r7u_data_00572580 = 0;
    r7u_data_00572590 = 0;
    r7u_data_0057257c = 0;
    r7u_data_0057258c = 0;
    r7u_data_00572588 = 0;
    r7u_data_00572598 = 0;
    GT_STORE_P(r7u_ptr_0057256c , &r7u_ptr_004c1040);
    r7u_data_0057259c = 0;
    r7u_callee_00360494(&r7u_data_00572180);
  }
  return &r7u_ptr_0057256c;
}
