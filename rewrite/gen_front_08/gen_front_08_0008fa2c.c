/* GT PSP EBOOT 0x0008fa2c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008fa2c(GenObj_front_08_arg0_aa0c08 *object)
{
  void *handle;
  s32 state;
  handle = gen_callee_0c0786_0035e344(0x8468);
  gen_callee_74d34c_0008f054(handle);
  GT_STORE_P(object->f_0_ptr1 , handle);
  if ((gen_u8_00571ea8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571ea8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571eb0 , gen_tbl_004bdd78);
    gen_callee_a3228d_00360494(gen_arru8_00571ea8);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571eb0);
  return;
}
