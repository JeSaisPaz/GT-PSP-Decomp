/* GT PSP EBOOT 0x00086554 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00086554(GenObj_front_08_arg0_b9bd75 *object)
{
  GenObj_front_08_00086554_ptr *entry;
  s32 state;
  entry = gen_callee_0c0786_0035e344(0x20);
  entry->f_1c = 0xffffffff;
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_10 = 0;
  entry->f_18 = 0xffffffff;
  GT_STORE_P(object->f_0_ptr1 , entry);
  if ((gen_u8_00571e78 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571e78), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e84 , gen_tbl_004bdb48);
    gen_callee_a3228d_00360494(gen_arru8_00571e78);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571e84);
  return;
}
