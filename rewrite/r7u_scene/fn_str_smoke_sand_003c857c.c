/* GT PSP EBOOT 0x003c857c - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_sand_003c857c(void)
{
  s32 tmp;
  if ((r7u_data_00572308 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572308), tmp != 0)))
  {
    r7u_callee_003c8538(&r7u_ptr_00572924, r7u_str_0049d174, 0x458);
    GT_STORE_P(r7u_ptr_00572924 , &r7u_ptr_004c0b18);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572308);
    return;
  }
  return;
}
