/* GT PSP EBOOT 0x003b9034 - leaf helper */
#include "gen_bulk2_38_d.h"

u8 *gen_38_d_003b9034(void)
{
  s32 state;
  if ((gen_u8_005721c0 == '\0') && ((state = gen_callee2_0036041c(gen_arrs8_005721c0), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572454 , gen_arru8_0048647c);
    gen_data_00572450 = 0;
    gen_data_00572458 = 0;
    gen_data_00572460 = 0;
    gen_data_00572470 = 0;
    gen_data_0057245c = 0;
    gen_data_0057246c = 0;
    gen_data_00572468 = 0;
    gen_data_00572478 = 0;
    GT_STORE_P(gen_ptr_0057244c , gen_tbl_004c03b8);
    gen_data_0057247c = 0;
    gen_callee_00360494(gen_arru8_005721c0);
  }
  return gen_arru8_0057244c;
}
