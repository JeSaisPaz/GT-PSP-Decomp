/* GT PSP EBOOT 0x003941c8 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003941c8(void)
{
  s32 tmp;
  if ((r7u_data_005710b8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710b8), tmp != 0)))
  {
    if ((r7u_data_005710f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710f0), tmp != 0)))
    {
      GT_STORE_P(r7u_ptr_005712b0 , &r7u_data_004bb670);
      GT_STORE_P(r7u_ptr_005712ac , &r7u_data_005712b4);
      r7u_data_005712a8 = 0;
      r7u_callee_00360494(&r7u_data_005710f0);
    }
    GT_STORE_P(r7u_ptr_005713e0 , &r7u_data_005712a8);
    r7u_callee_00360494(&r7u_data_005710b8);
  }
  if ((r7u_data_005710b0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710b0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005713dc , &r7u_data_004bbcd0);
    GT_STORE_P(r7u_ptr_005713d8 , &r7u_ptr_005713e0);
    r7u_data_005713d4 = 0;
    r7u_callee_00360494(&r7u_data_005710b0);
  }
  return &r7u_data_005713d4;
}
