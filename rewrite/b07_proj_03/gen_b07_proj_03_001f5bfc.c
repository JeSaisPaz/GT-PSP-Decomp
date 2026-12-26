/* GT PSP EBOOT 0x001f5bfc - leaf helper */
#include "b07_proj_03.h"
u8 *gen_b07_proj_03_001f5bfc(void)
{
  s32 state;
  if ((gen_u8_004f1b18 == '\0') && ((state = FUN_0036041c(gen_arrs8_004f1b18), state != 0)))
  {
    gen_data_004f1b28 = 0;
    gen_data_004f1b24 = 0;
    gen_data_004f1b20 = 0;
    FUN_00360494(gen_arru8_004f1b18);
    FUN_e041_00373b1c(gt_u32_from_ptr((const void *)gen_func_001f5d1c));
  }
  return gen_arru8_004f1b20;
}
