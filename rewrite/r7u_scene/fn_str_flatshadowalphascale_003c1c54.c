/* GT PSP EBOOT 0x003c1c54 - leaf helper */
#include "r7u_scene.h"

void fn_str_flatshadowalphascale_003c1c54(void)
{
  s32 tmp;
  if ((r7u_data_00572200 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572200), tmp != 0)))
  {
    r7u_callee_003c1c10(&r7u_ptr_0057279c, r7u_str_0049ce58, 0x10);
    GT_STORE_P(r7u_ptr_0057279c , &r7u_ptr_004c09d8);
    r7u_callee_003c1ae0();
    r7u_callee_00360494(&r7u_data_00572200);
    return;
  }
  return;
}
