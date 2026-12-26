/* GT PSP EBOOT 0x0003f230 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_0003f230(GenObj_front02_arg0_e5b49a *object)
{
  void *handle;
  s32 state;
  gen_callee_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b99a8);
  handle = gen_callee_0035e344(8);
  gen_callee_0008ac10(handle);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_00571180 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571180), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571188 , gen_tbl_004babd8);
    gen_callee_00360494(gen_arru8_00571180);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00571188);
  return;
}
