/* GT PSP EBOOT 0x0007d2f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007d2f8(GenObj_front_06_arg0_036316 *object)
{
  void *handle;
  s32 state;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bd2a0);
  handle = gen_callee_0c0786_0035e344(0x40);
  gen_callee_34dfda_0007d1f8(handle);
  GT_STORE_P(object->f_c_ptr1 , handle);
  if ((gen_u8_00571e18 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571e18), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e20 , gen_tbl_004bd378);
    gen_callee_a3228d_00360494(gen_arru8_00571e18);
  }
  GT_STORE_P(object->f_10 , gen_arru8_00571e20);
  return;
}
