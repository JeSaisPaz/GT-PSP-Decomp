/* GT PSP EBOOT 0x001f5e54 - leaf helper */
#include "b07_proj_03.h"
u8 *gen_b07_proj_03_001f5e54(void)
{
  s32 state;
  if ((gen_u8_004f1b10 == '\0') && ((state = FUN_0036041c(gen_arrs8_004f1b10), state != 0)))
  {
    GT_STORE_P(gen_ptr_004f1b3c , (GT_PTR32(void) *) gen_arru8_004f1b30);
    gen_data_004f1b40 = 0;
    gen_data_004f1b30 = 0;
    gen_data_004f1b34 = 0;
    GT_STORE_P(gen_ptr_004f1b38 , (GT_PTR32(void) *) gen_arru8_004f1b30);
    FUN_00360494(gen_arru8_004f1b10);
    FUN_00373b1c(gen_code_001f5e44);
  }
  return gen_arru8_004f1b2c;
}
