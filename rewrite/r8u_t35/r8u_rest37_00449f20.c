/* GT PSP EBOOT 0x00449f20 - leaf helper */
#include "r8u_t35.h"
#include "../include/gt_fpu.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r8u_rest37_00449f20(GenObj_rest37_arg0_08b33b *object, GenObj_rest37_arg1_8d580b *object2)
{
  s8 state;
  void *handle;
  GenObj_rest37_00449f20_ptr *entry;
  u32 result;
  GenObj_rest37_00449f20_ptr *entry2;
  s32 state2;
  u32 result2;
  u32 result3;
  u64 result4;
  state2 = object->f_0;
  handle = gen_callee_702498_00399db0();
  if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
  {
    result4 = gen_callee_c521c0_0036cf28(*((float *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x4)))) + 0x0)));
    object2->f_0_u64 = result4;
    return 1;
  }
  state2 = object->f_0;
  handle = gen_callee_607951_0044918c();
  if ((state2 == R8U_A(handle)) && ((entry = (void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4), entry != 0)))
  {
    result = entry->f_0;
    object2->f_4 = entry->f_4;
    object2->f_0 = result;
    return 1;
  }
  state2 = object->f_0;
  handle = gen_callee_7b8073_003c073c();
  if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
  {
    result4 = gen_callee_314a47_0036dce0((s32) (*((s8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4))));
    object2->f_0_u64 = result4;
    return 1;
  }
  state2 = object->f_0;
  handle = gen_callee_e4ef80_003c08b4();
  if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
  {
    state = *((s8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4));
  }
  else
  {
    state2 = object->f_0;
    handle = gen_callee_9cdfc8_003c05c4();
    if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
    {
      result4 = gen_callee_314a47_0036dce0((s32) (*((s16 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4))));
      goto label_1;
    }
    state2 = object->f_0;
    handle = gen_callee_0c4ce6_003c044c();
    if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
    {
      handle = R8U_P((s32) (*((s16 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4))));
      result4 = gen_callee_096fce_0036dce0(handle);
      if (((s32) R8U_A(handle)) < 0)
      {
        result4 = gen_callee_26c1d8_0036d328((s32) result4, (s32) (((u64) result4) >> 0x20), 0, 0x40f00000);
      }
      goto label_1;
    }
    state2 = object->f_0;
    handle = gen_callee_71a88b_003c02d4();
    if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
    {
      result4 = gen_callee_314a47_0036dce0(gt_fpu_bits(GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)->f_0));
      object2->f_0_u64 = result4;
      return 1;
    }
    state2 = object->f_0;
    handle = gen_callee_744573_0039a8d4();
    if ((state2 == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) != 0))
    {
      handle = R8U_P(*((s32 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)));
      result4 = gen_callee_096fce_0036dce0(handle);
      if (((s32) R8U_A(handle)) < 0)
      {
        result4 = gen_callee_26c1d8_0036d328((s32) result4, (s32) (((u64) result4) >> 0x20), 0, 0x41f00000);
      }
      goto label_1;
    }
    state2 = object->f_0;
    handle = gen_callee_7d85ac_003c015c();
    if ((state2 == R8U_A(handle)) && ((entry = (void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4), entry != 0)))
    {
      result4 = gen_callee_1c9cb8_0036ae80(entry->f_0, entry->f_4);
      object2->f_0_u64 = result4;
      return 1;
    }
    state2 = object->f_0;
    handle = gen_callee_b9a84b_003bffe4();
    if ((state2 == R8U_A(handle)) && ((entry2 = (void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4), entry2 != 0)))
    {
      result2 = entry2->f_0;
      result3 = entry2->f_4;
      handle = gen_callee_6e3ec3_0036ae4c(result2, result3, 0, 0);
      if (R8U_A(handle) < 1)
      {
        result4 = gen_callee_60fbba_0036ae80(((result2 & 1) | (result3 << 0x1f)) | (result2 >> 1), result3 >> 1);
        result = (u32) (((u64) result4) >> 0x20);
        result4 = gen_callee_26c1d8_0036d328((s32) result4, result, (s32) result4, result);
      }
      else
      {
        result4 = gen_callee_60fbba_0036ae80(result2, result3);
      }
      goto label_1;
    }
    state2 = object->f_0;
    handle = gen_callee_0f77e2_00398ebc();
    if ((state2 != R8U_A(handle)) || (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) == 0))
    {
      state2 = object->f_0;
      handle = gen_callee_58cc2a_003c0a2c();
      if (state2 != R8U_A(handle))
      {
        return 0;
      }
      if (((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4)) == 0)
      {
        return 0;
      }
      result4 = gen_callee_314a47_0036dce0((s32) (*((s8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4))));
      goto label_1;
    }
    state = *((s8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00449f20_1, object->f_4));
  }
  result4 = gen_callee_314a47_0036dce0((s32) state);
  if (state < 0)
  {
    result4 = gen_callee_26c1d8_0036d328((s32) result4, (s32) (((u64) result4) >> 0x20), 0, 0x40700000);
  }
  label_1:
  object2->f_0_u64 = result4;

  return 1;
}
