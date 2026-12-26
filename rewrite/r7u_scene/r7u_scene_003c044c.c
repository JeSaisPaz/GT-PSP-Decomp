/* GT PSP EBOOT 0x003c044c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c044c(void)
{
  s32 tmp;
  if ((r7u_data_00572178 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572178), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572540 , &r7u_data_0048647c);
    r7u_data_0057253c = 0;
    r7u_data_00572544 = 0;
    r7u_data_0057254c = 0;
    r7u_data_0057255c = 0;
    r7u_data_00572548 = 0;
    r7u_data_00572558 = 0;
    r7u_data_00572554 = 0;
    r7u_data_00572564 = 0;
    GT_STORE_P(r7u_ptr_00572538 , &r7u_ptr_004c1088);
    r7u_data_00572568 = 0;
    r7u_callee_00360494(&r7u_data_00572178);
  }
  return &r7u_ptr_00572538;
}
