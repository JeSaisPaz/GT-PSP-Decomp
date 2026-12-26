/* GT PSP EBOOT 0x003930a4 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003930a4(void)
{
  s32 tmp;
  if ((r7u_data_005710a8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710a8), tmp != 0)))
  {
    if ((r7u_data_005710f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710f0), tmp != 0)))
    {
      GT_STORE_P(r7u_ptr_005712b0 , &r7u_data_004bb670);
      GT_STORE_P(r7u_ptr_005712ac , &r7u_data_005712b4);
      r7u_data_005712a8 = 0;
      r7u_callee_00360494(&r7u_data_005710f0);
    }
    GT_STORE_P(r7u_ptr_005713bc , &r7u_data_005712a8);
    if ((r7u_data_00571008 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571008), tmp != 0)))
    {
      r7u_data_005713a8 = 0;
      r7u_data_005713a4 = 0;
      r7u_data_005713a0 = 0;
      r7u_callee_00360494(&r7u_data_00571008);
    }
    GT_STORE_P(r7u_ptr_005713c0 , &r7u_data_005713a0);
    r7u_callee_00360494(&r7u_data_005710a8);
  }
  if ((r7u_data_005710a0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710a0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005713b8 , &r7u_data_004bba88);
    GT_STORE_P(r7u_ptr_005713b4 , &r7u_ptr_005713bc);
    r7u_data_005713b0 = 0;
    r7u_callee_00360494(&r7u_data_005710a0);
  }
  return &r7u_data_005713b0;
}
