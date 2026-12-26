/* GT PSP EBOOT 0x003158a8 - leaf helper */
#include "gen_bulk2_2c_l.h"

u8 *gen_2c_l_003158a8(void)
{
  s32 state;
  if ((gen_u8_00564928 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00564928), state != 0)))
  {
    GT_STORE_P(gen_ptr_00564938 , gen_arru8_004b128c);
    gen_data_00564960 = 0;
    gen_data_00564934 = 0;
    gen_data_0056493c = 0;
    gen_data_00564940 = 0;
    gen_data_00564944 = 0;
    gen_data_0056494c = 0;
    gen_data_00564950 = 0;
    gen_data_00564954 = 0;
    gen_data_0056495c = 0;
    GT_STORE_P(gen_ptr_00564930 , gen_tbl_004d52e0);
    gen_callee_00360494(gen_arru8_00564928);
    gen_callee_00373b1c(gen_code_00315894);
  }
  return gen_arru8_00564930;
}
