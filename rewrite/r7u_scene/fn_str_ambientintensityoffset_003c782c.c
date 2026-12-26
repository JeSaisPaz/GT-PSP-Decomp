/* GT PSP EBOOT 0x003c782c - leaf helper */
#include "r7u_scene.h"

void fn_str_ambientintensityoffset_003c782c(void)
{
  s32 tmp;
  if ((r7u_data_00572228 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572228), tmp != 0)))
  {
    r7u_callee_003c77e8(&r7u_ptr_00572864, r7u_str_0049d004, 0x18);
    GT_STORE_P(r7u_ptr_00572864 , &r7u_ptr_004c0788);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572228);
    return;
  }
  return;
}
