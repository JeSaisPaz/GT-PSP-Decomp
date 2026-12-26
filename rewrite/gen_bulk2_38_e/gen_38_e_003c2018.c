/* GT PSP EBOOT 0x003c2018 - leaf helper */
#include "gen_bulk2_38_e.h"

u8 *gen_38_e_003c2018(void)
{
  s32 state;
  if ((gen_u8_005721f8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005721f8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005727ec , gen_arru8_0048647c);
    gen_data_005727e8 = 0;
    gen_data_005727f0 = 0;
    gen_data_005727f8 = 0;
    gen_data_00572808 = 0;
    gen_data_005727f4 = 0;
    gen_data_00572804 = 0;
    gen_data_00572800 = 0;
    gen_data_00572810 = 0;
    GT_STORE_P(gen_ptr_005727e4 , gen_tbl_004c0428);
    gen_data_00572814 = 0;
    gen_callee_00360494(gen_arru8_005721f8);
  }
  return gen_arru8_005727e4;
}
