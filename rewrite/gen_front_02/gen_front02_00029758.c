/* GT PSP EBOOT 0x00029758 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_00029758(GenObj_front02_arg0_a0a28d *object)
{
  void *handle;
  u32 result;
  s32 state;
  gen_callee_00226154(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b7bc0);
  handle = gen_callee_0035e344(0x10);
  gen_callee_00061d1c(handle);
  gen_callee_0021df8c(((void *) handle) + 8, gen_arrs32_004f2ed8);
  gen_callee_0021df8c(((void *) handle) + 0xc, gen_arrs32_004f2ed8);
  GT_STORE_P(object->f_18_ptr1 , handle);
  if ((gen_u8_00571160 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571160), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571168 , gen_tbl_004ba908);
    gen_callee_00360494(gen_arru8_00571160);
  }
  GT_STORE_P(object->f_1c , gen_arru8_00571168);
  result = gen_callee_0005c050(GT_LOAD_P(u32, object->f_18));
  object->f_14 = result;
  return result;
}
