/* GT PSP EBOOT 0x0023a7fc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023a7fc(GenObj_save_23_arg0_cbbf8a *object, u32 value2)
{
  void *handle;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cd3b0);
  handle = gen_callee_0c0786_0035e344(0x1c);
  gen_callee_ecd474_0030706c(handle);
  GT_STORE_P(object->f_14_ptr1 , handle);
  if ((gen_u8_00573170 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573170), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573178 , gen_tbl_004cde80);
    gen_callee_a3228d_00360494(gen_arru8_00573170);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00573178);
  gen_callee_e5d95b_00239710(GT_LOAD_P(s32, object->f_14), value2);
  return;
}
