/* GT PSP EBOOT 0x00112978 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00112978(u32 value, Arg1Object_03ffee *value2)
{
  s32 state;
  if ((gen_u8_004ee100 == '\0') && ((state = FUN_0036041c(gen_arrs8_004ee100), state != 0)))
  {
    GT_STORE_P(gen_ptr_004ee118 , (GT_PTR32(void) *) gen_tbl_004c1870);
    FUN_00360494(gen_arru8_004ee100);
    FUN_00373b1c(gen_code_00112a24);
  }
  FUN_001121d0(value, value2->u32_1c);
  FUN_002eddc8(value2->u32_4, gen_arru8_004ee118, 0x10000);
  return;
}
