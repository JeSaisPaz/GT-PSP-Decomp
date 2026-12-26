/* GT PSP EBOOT 0x003a0064 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_003a0064(void)
{
  s32 tmp;
  if ((r7u_data_005710d8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710d8), tmp != 0)))
  {
    if ((r7u_data_005710f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710f0), tmp != 0)))
    {
      GT_STORE_P(r7u_ptr_005712b0 , &r7u_data_004bb670);
      GT_STORE_P(r7u_ptr_005712ac , &r7u_data_005712b4);
      r7u_data_005712a8 = 0;
      r7u_callee_00360494(&r7u_data_005710f0);
    }
    GT_STORE_P(r7u_ptr_00571de0 , &r7u_data_005712a8);
    r7u_callee_00360494(&r7u_data_005710d8);
  }
  if ((r7u_data_005710d0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005710d0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571ddc , &r7u_data_004bcfd8);
    GT_STORE_P(r7u_ptr_00571dd8 , &r7u_ptr_00571de0);
    r7u_data_00571dd4 = 0;
    r7u_callee_00360494(&r7u_data_005710d0);
  }
  return &r7u_data_00571dd4;
}
