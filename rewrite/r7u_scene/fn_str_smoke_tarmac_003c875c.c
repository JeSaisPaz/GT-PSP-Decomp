/* GT PSP EBOOT 0x003c875c - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_tarmac_003c875c(void)
{
  s32 tmp;
  if ((r7u_data_00572318 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572318), tmp != 0)))
  {
    r7u_callee_003c8718(&r7u_ptr_00572944, r7u_str_0049d18c, 0x438);
    GT_STORE_P(r7u_ptr_00572944 , &r7u_ptr_004c0a78);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572318);
    return;
  }
  return;
}
