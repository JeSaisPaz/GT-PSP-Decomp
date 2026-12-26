/* GT PSP EBOOT 0x003c755c - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowenvintensityoffset_003c755c(void)
{
  s32 tmp;
  if ((r7u_data_00572210 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572210), tmp != 0)))
  {
    r7u_callee_003c7518(&r7u_ptr_00572834, r7u_str_0049cfb4, 0x24);
    GT_STORE_P(r7u_ptr_00572834 , &r7u_ptr_004c0878);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572210);
    return;
  }
  return;
}
