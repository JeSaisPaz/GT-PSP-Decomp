/* GT PSP EBOOT 0x003ad544 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ad544(void)
{
  u8 *tmp;
  if ((r7u_data_00571f50 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571f50), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571f74 , gt_ptr_from_u32(0x1001));
    GT_STORE_P(r7u_ptr_00571f68 , &r7u_ptr_00571f68);
    r7u_data_00571f6c = 0;
    r7u_data_00571f60 = 0;
    r7u_data_00571f64 = 0;
    GT_STORE_P(r7u_ptr_00571f70 , &r7u_ptr_00571f68);
    r7u_data_00571f78 = 0;
    r7u_data_00571f7c = 0;
    r7u_data_00571f80 = 0;
    r7u_data_00571f5c = 0;
    r7u_callee_00360494(&r7u_data_00571f50);
    r7u_callee_00373b1c(r7u_fn_000ae76c);
  }
  return &r7u_data_00571f5c;
}
