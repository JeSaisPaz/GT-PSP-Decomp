/* GT PSP EBOOT 0x001794ac - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_001794ac(Arg0Object_06b1b7 *value)
{
  s32 state;
  if ((gen_u8_004f0098 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_004f0098), state != 0)))
  {
    GT_STORE_P(gen_ptr_004f00a0 , 0);
    FUN_00360494(gen_arru8_004f0098);
  }
  if (value != 0)
  {
    GT_STORE_P(value->ptr_c , (void *) GT_LOAD_P(void, gen_ptr_004f00a0));
    GT_STORE_P(gen_ptr_004f00a0 , (GT_PTR32(void) *) value);
  }
  return GT_LOAD_P(void, gen_ptr_004f00a0);
}
