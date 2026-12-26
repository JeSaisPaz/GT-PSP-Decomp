/* GT PSP EBOOT 0x003b564c - leaf helper */
#include "gen_bulk2_38_d.h"

u8 *gen_38_d_003b564c(void)
{
  s32 state;
  if ((gen_u8_00572028 == '\0') && ((state = gen_callee2_0036041c(gen_arrs8_00572028), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572098 , gen_arru8_00486384);
    gen_data_00572094 = 0;
    gen_data_0057209c = 0;
    gen_data_005720a4 = 0;
    gen_data_005720b4 = 0;
    gen_data_005720a0 = 0;
    gen_data_005720b0 = 0;
    gen_data_005720ac = 0;
    gen_data_005720bc = 0;
    GT_STORE_P(gen_ptr_00572090 , gen_tbl_004bfd58);
    gen_data_005720c0 = 0;
    gen_callee_00360494(gen_arru8_00572028);
  }
  return gen_arru8_00572090;
}
