/* GT PSP EBOOT 0x003c7a0c - leaf helper */
#include "r7u_scene.h"

void fn_str_specularintensityoffset_003c7a0c(void)
{
  s32 tmp;
  if ((r7u_data_00572238 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572238), tmp != 0)))
  {
    r7u_callee_003c79c8(&r7u_ptr_00572884, r7u_str_0049d03c, 0x10);
    GT_STORE_P(r7u_ptr_00572884 , &r7u_ptr_004c06e8);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572238);
    return;
  }
  return;
}
