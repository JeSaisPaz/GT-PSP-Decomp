/* GT PSP EBOOT 0x00042374 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00042374(GenObj_front_04_arg0_e5b49a *object, void *value2)
{
  void *handle;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b9678);
  handle = gen_callee_0c0786_0035e344(8);
  gen_callee_a95315_00090574(handle, value2);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_005711b0 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005711b0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005711b8 , gen_tbl_004bad68);
    gen_callee_a3228d_00360494(gen_arru8_005711b0);
  }
  GT_STORE_P(object->f_18 , gen_arru8_005711b8);
  return;
}
