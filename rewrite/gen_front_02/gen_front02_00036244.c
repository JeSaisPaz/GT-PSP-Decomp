/* GT PSP EBOOT 0x00036244 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00036244(GenObj_front02_arg0_e5b49a *object)
{
  void *handle;
  s32 state;
  gen_callee_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b9ab8);
  handle = gen_callee_0035e344(0x20);
  gen_callee_0012db74(handle);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_00571170 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571170), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571178 , gen_tbl_004baba8);
    gen_callee_00360494(gen_arru8_00571170);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00571178);
  return;
}
