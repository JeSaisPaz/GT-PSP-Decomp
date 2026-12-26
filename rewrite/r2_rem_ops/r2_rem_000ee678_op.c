/* GT PSP EBOOT 0x000ee678 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ee678_op(GenObj_rem_arg0_23c0b1 *object)
{
  void *handle;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004bfb48);
  object->f_4 = 0;
  handle = gen_callee_0035e344(0x9d0);
  gen_callee_000edbb8(handle);
  GT_STORE_P(object->f_8_ptr1 , handle);
  if ((gen_u8_00572008 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572008), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572010 , gen_tbl_004bfb78);
    gen_callee_00360494(gen_arru8_00572008);
  }
  GT_STORE_P(object->f_c , gen_arru8_00572010);
  return;
}
