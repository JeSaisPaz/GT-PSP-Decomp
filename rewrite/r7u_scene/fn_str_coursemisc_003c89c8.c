/* GT PSP EBOOT 0x003c89c8 - leaf helper */
#include "r7u_scene.h"

void fn_str_coursemisc_003c89c8(void)
{
  s32 tmp;
  if ((r7u_data_00572330 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572330), tmp != 0)))
  {
    r7u_callee_003be64c(&r7u_ptr_00572974, r7u_str_0049d1ac, 0x3ec);
    GT_STORE_P(r7u_ptr_00572974 , &r7u_ptr_004c04c0);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572330);
    return;
  }
  return;
}
