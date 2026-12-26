/* GT PSP EBOOT 0x0005bd54 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005bd54(GenObj_front_04_arg0_15f4f0 *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  s32 state;
  s32 offset;
  offset = GT_LOAD_P(GenObj_front_04_GenObjNest_0005bd54_1, object->f_0)->f_5ac;
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005bd54_1, object->f_0)->f_3fdb = 1;
  gen_callee_c4140d_000d3158(offset, 0);
  while (state = gen_callee_50281c_0005abdc(object), state != 0)
  {
    gen_callee_1bd57e_0032a2b8(16000);
  }

  gen_callee_14dadf_000d2e9c(offset);
  while (state = gen_callee_b036a0_0005a9b8(object), state != 0)
  {
    gen_callee_1bd57e_0032a2b8(16000);
  }

  gen_callee_fab9c0_0031847c();
  gen_callee_a188cb_000d1ed0(offset + 4, 0, value3, value4, 0);
  state = gen_callee_0d210a_000da9cc(offset);
  if (state != 0)
  {
    gen_callee_db1670_000d5fb4(offset, offset + 4);
  }
  gen_callee_10257e_000d4154(gt_ptr_from_u32(offset), 1);
  return 1;
}
