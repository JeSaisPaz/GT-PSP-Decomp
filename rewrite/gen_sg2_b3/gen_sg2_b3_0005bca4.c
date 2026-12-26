/* GT PSP EBOOT 0x0005bca4 - leaf helper */
#include "gen_sg2_b3.h"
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

u32 gen_sg2_b3_0005bca4(GenObj_sg2_b3_arg0_6ecc8b *object)
{
  s32 state;
  s32 offset;
  void *handle;
  offset = 0;
  handle = GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_2, GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_1, object->f_0)->f_5ac);
  gen_callee_a19402_000d2ad0(handle);
  while (1)
  {
    offset = offset + 1;
    state = gen_callee_55b784_000d2b38(handle);
    if (state != 0)
    {
      return 1;
    }
    state = gen_callee_fe5f67_00316844();
    if (state != 0)
      break;
    state = gen_callee_f73e4b_000d0c9c((GenObj_sg2_b3_GenObjNest_0005bca4_2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_2, GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_1, object->f_0)->f_5ac)) + 4));
    if ((state != 0) && (GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_2, GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005bca4_1, object->f_0)->f_5ac)->f_5bc == '\0'))
    {
      return 0;
    }
    gen_callee_1bd57e_0032a2b8(100000);
    if (offset == 0x1c2)
    {
      return 0;
    }
  }

  return 0;
}
