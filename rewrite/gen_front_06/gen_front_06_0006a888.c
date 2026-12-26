/* GT PSP EBOOT 0x0006a888 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006a888(GenObj_front_06_arg0_eefed2 *object, void *object2, u32 value3)
{
  void *handle;
  s32 state;
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bb770);
  handle = gen_callee_0c0786_0035e344(0x3c);
  gen_callee_b4b9be_0006d908(handle);
  gen_callee_f73e7a_0006bc04(((void *) handle) + 0x14);
  gen_callee_ae5eea_000704fc(((void *) handle) + 0x28);
  gen_callee_35242f_0006b8b4(((void *) handle) + 0x14, 1);
  GT_STORE_P(object->f_70_ptr1 , handle);
  if ((gen_u8_005712e0 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005712e0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005712e8 , gen_tbl_004bb7a8);
    gen_callee_a3228d_00360494(gen_arru8_005712e0);
  }
  GT_STORE_P(object->f_74 , gen_arru8_005712e8);
  gen_callee_3239f2_00066aa4(object, GT_LOAD_P(s32, object->f_70));
  return;
}
