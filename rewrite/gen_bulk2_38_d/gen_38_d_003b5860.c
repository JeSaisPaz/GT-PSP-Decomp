/* GT PSP EBOOT 0x003b5860 - leaf helper */
#include "gen_bulk2_38_d.h"

u8 *gen_38_d_003b5860(void)
{
  s32 state;
  if ((gen_u8_00572020 == '\0') && ((state = gen_callee2_0036041c(gen_arrs8_00572020), state != 0)))
  {
    GT_STORE_P(gen_ptr_005720d0 , gen_arru8_00486384);
    gen_data_005720cc = 0;
    gen_data_005720d4 = 0;
    gen_data_005720dc = 0;
    gen_data_005720ec = 0;
    gen_data_005720d8 = 0;
    gen_data_005720e8 = 0;
    gen_data_005720e4 = 0;
    gen_data_005720f4 = 0;
    GT_STORE_P(gen_ptr_005720c8 , gen_tbl_004bfc98);
    gen_data_005720f8 = 0;
    gen_callee_00360494(gen_arru8_00572020);
  }
  return gen_arru8_005720c8;
}
