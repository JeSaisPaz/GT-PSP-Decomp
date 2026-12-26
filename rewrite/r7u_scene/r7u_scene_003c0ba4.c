/* GT PSP EBOOT 0x003c0ba4 - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c0ba4(void)
{
  s32 tmp;
  if ((r7u_data_005721a0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721a0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572644 , &r7u_data_0048647c);
    r7u_data_00572640 = 0;
    r7u_data_00572648 = 0;
    r7u_data_00572650 = 0;
    r7u_data_00572660 = 0;
    r7u_data_0057264c = 0;
    r7u_data_0057265c = 0;
    r7u_data_00572658 = 0;
    r7u_data_00572668 = 0;
    GT_STORE_P(r7u_ptr_0057263c , &r7u_ptr_004c0f20);
    r7u_data_0057266c = 0;
    r7u_callee_00360494(&r7u_data_005721a0);
  }
  return &r7u_ptr_0057263c;
}
