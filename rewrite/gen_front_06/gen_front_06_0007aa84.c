/* GT PSP EBOOT 0x0007aa84 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007aa84(GenObj_front_06_arg0_eefed2 *object, void *object2, u32 value3)
{
  void *handle;
  s32 state;
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bd0c8);
  handle = gen_callee_0c0786_0035e344(0x14);
  gen_callee_41927e_0007d248(handle);
  GT_STORE_P(object->f_70_ptr1 , handle);
  if ((gen_u8_00571de8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571de8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571df0 , gen_tbl_004bd100);
    gen_callee_a3228d_00360494(gen_arru8_00571de8);
  }
  GT_STORE_P(object->f_74 , gen_arru8_00571df0);
  gen_callee_3239f2_00066aa4(object, GT_LOAD_P(s32, object->f_70));
  return;
}
