/* GT PSP EBOOT 0x00061d1c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00061d1c(GenObj_front_06_arg0_aa0c08 *object)
{
  void *handle;
  s32 state;
  handle = gen_callee_0c0786_0035e344(0x46b0);
  gen_callee_e8e2b1_0038c7f8(handle);
  GT_STORE_P(object->f_0_ptr1 , handle);
  if ((gen_u8_00571228 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571228), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571260 , gen_tbl_004bb598);
    gen_callee_a3228d_00360494(gen_arru8_00571228);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571260);
  return;
}
