/* GT PSP EBOOT 0x002c02fc - leaf helper */
#include "r5_up102.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up102_002c02fc(GenObj_up102_arg0_aa0c08 *object)
{
  void *handle;
  s32 state;
  handle = gen_callee_0c0786_0035e344(0xdac);
  gen_callee_f91f6f_002c01f4(handle);
  GT_STORE_P(object->f_0_ptr1 , handle);
  if ((gen_u8_00573198 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573198), state != 0)))
  {
    GT_STORE_P(gen_ptr_005731a0 , gen_tbl_004d2660);
    gen_callee_a3228d_00360494(gen_arru8_00573198);
  }
  GT_STORE_P(object->f_4 , gen_arru8_005731a0);
  return;
}
