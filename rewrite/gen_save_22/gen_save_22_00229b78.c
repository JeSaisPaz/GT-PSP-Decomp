/* GT PSP EBOOT 0x00229b78 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00229b78(GenObj_save_22_arg0_e5b49a *object)
{
  void *handle;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba6a0);
  handle = gen_callee_0c0786_0035e344(0x28);
  gen_callee_5d0ad8_00305f98(handle);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_00573148 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573148), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573150 , gen_tbl_004cde00);
    gen_callee_a3228d_00360494(gen_arru8_00573148);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00573150);
  return;
}
