/* GT PSP EBOOT 0x003c764c - leaf helper */
#include "r7u_scene.h"

void fn_str_envintensityoffset_003c764c(void)
{
  s32 tmp;
  if ((r7u_data_00572218 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572218), tmp != 0)))
  {
    r7u_callee_003c7608(&r7u_ptr_00572844, r7u_str_0049cfd0, 0x20);
    GT_STORE_P(r7u_ptr_00572844 , &r7u_ptr_004c0828);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572218);
    return;
  }
  return;
}
