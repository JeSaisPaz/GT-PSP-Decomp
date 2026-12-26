/* GT PSP EBOOT 0x003c10ac - leaf helper */
#include "gen_bulk2_38_e.h"

u8 *gen_38_e_003c10ac(void)
{
  s32 state;
  if ((gen_u8_005721f0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005721f0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005726e0 , gen_arru8_0048647c);
    gen_data_005726dc = 0;
    gen_data_005726e4 = 0;
    gen_data_005726ec = 0;
    gen_data_005726fc = 0;
    gen_data_005726e8 = 0;
    gen_data_005726f8 = 0;
    gen_data_005726f4 = 0;
    gen_data_00572704 = 0;
    GT_STORE_P(gen_ptr_005726d8 , gen_tbl_004c0cd0);
    gen_data_00572708 = 0;
    gen_callee_00360494(gen_arru8_005721f0);
  }
  return gen_arru8_005726d8;
}
