/* GT PSP EBOOT 0x000a7254 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a7254_op(GenObj_rem_arg0_aa0c08 *object)
{
  void *handle;
  s32 state;
  handle = gen_callee_0035e344(0x2e0);
  gen_callee_000a71f0(handle);
  GT_STORE_P(object->f_0_ptr1 , handle);
  if ((gen_u8_00571f38 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571f38), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571f40 , gen_tbl_004beea8);
    gen_callee_00360494(gen_arru8_00571f38);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571f40);
  return;
}
