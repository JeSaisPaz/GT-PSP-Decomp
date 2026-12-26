/* GT PSP EBOOT 0x0038b4b0 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_0038b4b0(void)
{
  s32 tmp;
  if ((r7u_data_00571148 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571148), tmp != 0)))
  {
    if ((r7u_data_00571158 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571158), tmp != 0)))
    {
      if ((r7u_data_00570ff0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00570ff0), tmp != 0)))
      {
        GT_STORE_P(r7u_ptr_00571254 , &r7u_data_004bb5c0);
        GT_STORE_P(r7u_ptr_00571250 , &r7u_data_00571258);
        r7u_data_0057124c = 0;
        r7u_callee_00360494(&r7u_data_00570ff0);
      }
      GT_STORE_P(r7u_ptr_00571270 , &r7u_data_0057124c);
      if ((r7u_data_00571138 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571138), tmp != 0)))
      {
        r7u_data_00571248 = 0;
        r7u_data_00571244 = 0;
        r7u_data_00571240 = 0;
        r7u_callee_00360494(&r7u_data_00571138);
      }
      GT_STORE_P(r7u_ptr_00571274 , &r7u_data_00571240);
      r7u_callee_00360494(&r7u_data_00571158);
    }
    if ((r7u_data_00571150 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571150), tmp != 0)))
    {
      GT_STORE_P(r7u_ptr_0057126c , &r7u_data_004bb5c0);
      GT_STORE_P(r7u_ptr_00571268 , &r7u_ptr_00571270);
      r7u_data_00571264 = 0;
      r7u_callee_00360494(&r7u_data_00571150);
    }
    GT_STORE_P(r7u_ptr_00571288 , &r7u_data_00571264);
    r7u_callee_00360494(&r7u_data_00571148);
  }
  if ((r7u_data_00571140 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571140), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571284 , &r7u_data_004bb5c8);
    GT_STORE_P(r7u_ptr_00571280 , &r7u_ptr_00571288);
    r7u_data_0057127c = 0;
    r7u_callee_00360494(&r7u_data_00571140);
  }
  return &r7u_data_0057127c;
}
