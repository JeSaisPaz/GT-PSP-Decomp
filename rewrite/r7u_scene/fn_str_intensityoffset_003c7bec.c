/* GT PSP EBOOT 0x003c7bec - leaf helper */
#include "r7u_scene.h"

void fn_str_intensityoffset_003c7bec(void)
{
  s32 tmp;
  if ((r7u_data_00572248 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572248), tmp != 0)))
  {
    r7u_callee_003c7ba8(&r7u_ptr_005728a4, r7u_str_0049d06c, 8);
    GT_STORE_P(r7u_ptr_005728a4 , &r7u_ptr_004c0648);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572248);
    return;
  }
  return;
}
