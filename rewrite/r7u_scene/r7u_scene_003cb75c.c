/* GT PSP EBOOT 0x003cb75c - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003cb75c(void)
{
  s32 tmp;
  if ((r7u_data_00572988 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572988), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572990 , &r7u_ptr_004c1370);
    r7u_callee_00360494(&r7u_data_00572988);
  }
  return &r7u_ptr_00572990;
}
