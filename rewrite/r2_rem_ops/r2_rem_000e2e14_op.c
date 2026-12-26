/* GT PSP EBOOT 0x000e2e14 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e2e14_op(GenObj_rem_arg0_85379c *object, s32 value2)
{
  void *handle;
  s32 result;
  u32 result2;
  u64 result3;
  s32 state;
  result2 = GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_ac;
  result3 = gen_callee_3cfe1d_000e2d90(object, 0xffffffff);
  gen_callee_06aaaf_000eb438(result2, 0x50, (s32) result3, (s32) (((u64) result3) >> 0x20));
  handle = gen_callee_bdb3e6_0030579c();
  handle = gen_callee_3a4870_00305974(handle);
  gen_callee_cdd41f_000eb430(result2, 3, handle);
  handle = gen_callee_83004e_fix9e5fde_00304a88(GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_a8);
  gen_callee_eccb46_000eb438(result2, 0x18, handle, 0);
  result = gen_callee_fa6654_fix26ccd3_00304a70(GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_a8);
  gen_callee_06aaaf_000eb438(result2, 5, result, result >> 0x1f);
  gen_callee_06aaaf_000eb438(result2, 6, GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_550, GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_550 >> 0x1f);
  state = GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_548;
  if (state == (-1))
  {
    handle = 0;
  }
  else
  {
    handle = (void *) 1;
    if (state != GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_54c)
    {
      handle = 0;
    }
  }
  gen_callee_eccb46_000eb438(result2, 4, handle, 0);
  gen_callee_06aaaf_000eb438(result2, 1, GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)->f_548, (*((s32 *) (((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)) + 0x548))) >> 0x1f);
  handle = gen_callee_5e0064_00304aa0(*((u32 *) (((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)) + 0xa8)));
  gen_callee_cdd41f_000eb430(result2, 0x2e, handle);
  gen_callee_06aaaf_000eb438(result2, 2, *((s32 *) (((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)) + 0x54c)), (*((s32 *) (((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e2e14_1, object->f_0)) + 0x54c))) >> 0x1f);
  gen_callee_06aaaf_000eb438(result2, 0x17, value2, value2 >> 0x1f);
  return;
}
