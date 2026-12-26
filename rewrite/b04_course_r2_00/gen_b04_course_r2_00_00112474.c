/* GT PSP EBOOT 0x00112474 - leaf helper */
#include "b04_course_r2_00.h"
u8 *gen_b04_course_r2_00_00112474(void)
{
  s32 state;
  if ((gen_u8_004ee108 == '\0') && ((state = FUN_0036041c(gen_arrs8_004ee108), state != 0)))
  {
    gen_data_004ee114 = 0;
    GT_STORE_P(gen_ptr_004ee110 , (GT_PTR32(void) *) gen_tbl_004c1840);
    FUN_00360494(gen_arru8_004ee108);
    FUN_00373b1c(gen_code_00112a10);
  }
  return gen_arru8_004ee110;
}
