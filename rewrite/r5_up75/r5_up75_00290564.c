/* GT PSP EBOOT 0x00290564 - leaf helper */
#include "r5_up75.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up75_00290564(GenObj_up75_arg0_69db38 *object, s32 value2, s32 value3, u32 value4)
{
  void *handle;
  gen_callee_d357c2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba0e0);
  object->f_14 = 0;
  object->f_18 = value3;
  object->f_1c = value3;
  object->f_20 = value4;
  if (value3 == 0)
  {
    return;
  }
  handle = gen_callee_a2d4b7_00331840(value4, value3);
  GT_STORE_P(object->f_14_ptr2 , (void *) handle);
  if (value2 == 0)
  {
    gen_callee_e5cf48_00332018(handle, 0, value3);
    return;
  }
  gen_callee_1879d9_00375a88(handle, value2, value3);
  return;
}
