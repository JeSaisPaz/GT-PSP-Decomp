/* GT PSP EBOOT 0x00076f08 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076f08(GenObj_front_06_arg0_4e8568 *object)
{
  void *handle;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004bbda8);
  handle = gen_callee_0c0786_0035e344(0x56c);
  gen_callee_29384f_00076e54(handle);
  GT_STORE_P(object->f_4_ptr1 , handle);
  if ((gen_u8_005713e8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005713e8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005713f0 , gen_tbl_004bbe28);
    gen_callee_a3228d_00360494(gen_arru8_005713e8);
  }
  GT_STORE_P(object->f_8 , gen_arru8_005713f0);
  return;
}
