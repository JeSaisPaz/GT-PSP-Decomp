/* GT PSP EBOOT 0x003c073c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c073c(void)
{
  s32 tmp;
  if ((r7u_data_00572188 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572188), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005725a8 , &r7u_data_0048647c);
    r7u_data_005725a4 = 0;
    r7u_data_005725ac = 0;
    r7u_data_005725b4 = 0;
    r7u_data_005725c4 = 0;
    r7u_data_005725b0 = 0;
    r7u_data_005725c0 = 0;
    r7u_data_005725bc = 0;
    r7u_data_005725cc = 0;
    GT_STORE_P(r7u_ptr_005725a0 , &r7u_ptr_004c0ff8);
    r7u_data_005725d0 = 0;
    r7u_callee_00360494(&r7u_data_00572188);
  }
  return &r7u_ptr_005725a0;
}
