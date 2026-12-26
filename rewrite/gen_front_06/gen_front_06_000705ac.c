/* GT PSP EBOOT 0x000705ac - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000705ac(GenObj_front_06_arg0_036316 *object)
{
  void *handle;
  s32 state;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bba98);
  handle = gen_callee_0c0786_0035e344(0x1c);
  gen_callee_ccf2ed_00070338(handle);
  GT_STORE_P(object->f_c_ptr1 , handle);
  if ((gen_u8_005713c8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005713c8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005713d0 , gen_tbl_004bbac0);
    gen_callee_a3228d_00360494(gen_arru8_005713c8);
  }
  GT_STORE_P(object->f_10 , gen_arru8_005713d0);
  return;
}
