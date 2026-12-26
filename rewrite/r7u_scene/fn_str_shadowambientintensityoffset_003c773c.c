/* GT PSP EBOOT 0x003c773c - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowambientintensityoffset_003c773c(void)
{
  s32 tmp;
  if ((r7u_data_00572220 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572220), tmp != 0)))
  {
    r7u_callee_003c76f8(&r7u_ptr_00572854, r7u_str_0049cfe4, 0x1c);
    GT_STORE_P(r7u_ptr_00572854 , &r7u_ptr_004c07d8);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572220);
    return;
  }
  return;
}
