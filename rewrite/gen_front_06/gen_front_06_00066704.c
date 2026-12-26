/* GT PSP EBOOT 0x00066704 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00066704(GenObj_front_06_arg0_4e8568 *object)
{
  void *handle;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004bb680);
  handle = gen_callee_0c0786_0035e344(0x4244);
  gen_callee_ef9e11_000665c8(handle);
  GT_STORE_P(object->f_4_ptr1 , handle);
  if ((gen_u8_005712d0 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005712d0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005712d8 , gen_tbl_004bb690);
    gen_callee_a3228d_00360494(gen_arru8_005712d0);
  }
  GT_STORE_P(object->f_8 , gen_arru8_005712d8);
  return;
}
