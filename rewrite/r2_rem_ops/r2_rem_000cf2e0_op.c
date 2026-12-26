/* GT PSP EBOOT 0x000cf2e0 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

GenObj_rem_arg1_595892 *r2_rem_000cf2e0_op(float value_float, GenObj_rem_arg1_595892 *object2, GenObj_rem_arg2_af5b4d *object3, u32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_000cf2e0 frame;
  GenObj_rem_000cf2e0_ptr *entry;
  GenObj_rem_000cf2e0_ptr2 *entry2;
  s32 state;
  u32 result;
  object2->f_0 = 0;
  object2->f_4 = GenBitsF32((u32) 0);
  object2->f_8 = 0;
  entry = (void *) GT_LOAD_FN(GenVfn_000cf2e0_1, GT_LOAD_P(GenVt_000cf2e0_obj1, ((GenObj_rem_000cf2e0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000cf2e0_ptr, object3->f_0)->f_14c))->f_0)->f_2c)(((GenObj_rem_000cf2e0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000cf2e0_ptr, object3->f_0)->f_14c)), object3, gt_ptr_from_u32(value4), value_float);
  if ((entry != 0) && ((entry2 = (void *) GT_LOAD_FN(GenVfn_000cf2e0_2, GT_LOAD_P(GenVt_000cf2e0_ptr, entry->f_0)->f_1c)(entry), entry2 != 0)))
  {
    state = gen_callee_cd0247_000d75c4(GT_LOAD_P(GenObj_rem_000cf2e0_ptr, object3->f_0));
    if (state != 0)
    {
      frame.f_88 = 1;
      frame.f_84 = 0;
      frame.f_7c = 0;
      frame.f_74 = 0;
      frame.f_80 = value4;
      frame.f_78 = value;
      GT_LOAD_FN(GenVfn_000cf2e0_3, GT_LOAD_P(GenVt_000cf2e0_ptr2, entry2->f_0)->f_8)(entry2, entry, &frame.f_88);
      object2->f_4 = GenAddF(frame.f_58, 5.0f);
      object2->f_0 = frame.f_60;
      object2->f_8 = gt_fpu_bits(GenNegF(frame.f_5c));
      frame.f_8c = 0xffffffff;
      frame.f_90 = 0;
      result = gen_callee_cd0247_000d75c4(GT_LOAD_P(GenObj_rem_000cf2e0_ptr, object3->f_0));
      gen_callee_bf0ede_000f6b84(result, &frame.f_c0, object2);
      object2->f_8 = frame.f_b8;
      object2->f_4 = GenBitsF32((u32) frame.f_bc);
      object2->f_0 = frame.f_c0;
    }
  }
  return object2;
}
