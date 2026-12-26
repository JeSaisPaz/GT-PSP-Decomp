/* GT PSP EBOOT 0x00391c50 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00391c50(void)
{
  s32 tmp;
  if ((r7u_data_00571088 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571088), tmp != 0)))
  {
    if ((r7u_data_005710f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710f0), tmp != 0)))
    {
      GT_STORE_P(r7u_ptr_005712b0 , &r7u_data_004bb670);
      GT_STORE_P(r7u_ptr_005712ac , &r7u_data_005712b4);
      r7u_data_005712a8 = 0;
      r7u_callee_00360494(&r7u_data_005710f0);
    }
    GT_STORE_P(r7u_ptr_00571330 , &r7u_data_005712a8);
    r7u_callee_00360494(&r7u_data_00571088);
  }
  if ((r7u_data_00571080 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571080), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057132c , &r7u_data_004bb930);
    GT_STORE_P(r7u_ptr_00571328 , &r7u_ptr_00571330);
    r7u_data_00571324 = 0;
    r7u_callee_00360494(&r7u_data_00571080);
  }
  return &r7u_data_00571324;
}
