/* GT PSP EBOOT 0x003c08b4 - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c08b4(void)
{
  s32 tmp;
  if ((r7u_data_00572190 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572190), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005725dc , &r7u_data_0048647c);
    r7u_data_005725d8 = 0;
    r7u_data_005725e0 = 0;
    r7u_data_005725e8 = 0;
    r7u_data_005725f8 = 0;
    r7u_data_005725e4 = 0;
    r7u_data_005725f4 = 0;
    r7u_data_005725f0 = 0;
    r7u_data_00572600 = 0;
    GT_STORE_P(r7u_ptr_005725d4 , &r7u_ptr_004c0fb0);
    r7u_data_00572604 = 0;
    r7u_callee_00360494(&r7u_data_00572190);
  }
  return &r7u_ptr_005725d4;
}
