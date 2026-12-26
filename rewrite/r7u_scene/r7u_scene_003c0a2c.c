/* GT PSP EBOOT 0x003c0a2c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c0a2c(void)
{
  s32 tmp;
  if ((r7u_data_00572198 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572198), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572610 , &r7u_data_0048647c);
    r7u_data_0057260c = 0;
    r7u_data_00572614 = 0;
    r7u_data_0057261c = 0;
    r7u_data_0057262c = 0;
    r7u_data_00572618 = 0;
    r7u_data_00572628 = 0;
    r7u_data_00572624 = 0;
    r7u_data_00572634 = 0;
    GT_STORE_P(r7u_ptr_00572608 , &r7u_ptr_004c0f68);
    r7u_data_00572638 = 0;
    r7u_callee_00360494(&r7u_data_00572198);
  }
  return &r7u_ptr_00572608;
}
