/* GT PSP EBOOT 0x000412d4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_000412d4(GenObj_front_04_arg0_e5b49a *object, void *value2)
{
  void *handle;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b9788);
  handle = gen_callee_0c0786_0035e344(8);
  gen_callee_216ac6_0008ff7c(handle);
  gen_callee_970465_0008fc40(handle, value2);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_005711a0 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005711a0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005711a8 , gen_tbl_004bac38);
    gen_callee_a3228d_00360494(gen_arru8_005711a0);
  }
  GT_STORE_P(object->f_18 , gen_arru8_005711a8);
  return;
}
