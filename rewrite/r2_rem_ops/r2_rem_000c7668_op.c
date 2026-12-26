/* GT PSP EBOOT 0x000c7668 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000c7668_op(float value_float, GenObj_rem_arg1_84ceb8 *value2, GenObj_rem_arg2_1ceffc *object3, GenObj_rem_arg3_cc991f *object4, GenObj_rem_arg4_daed71 *object5)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_000c7668 frame;
  GenObj_rem_000c7668_ptr *entry;
  u32 word;
  u32 word2;
  word = value2->f_5f0;
  word2 = value2->f_5f4;
  entry = (void *) GT_LOAD_FN(GenVfn_000c7668_2, GT_LOAD_P(GenVt_000c7668_object3, object3->f_0)->f_1c)(object3, value2->f_2c, object4, object5, value_float);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000c7668_3, GT_LOAD_P(GenVt_000c7668_ptr, entry->f_0)->f_10)(entry, frame.f_d0);
    frame.f_80 = value2->f_30;
    frame.f_84 = 2;
    if (frame.f_80 != 4)
    {
      frame.f_84 = 0;
    }
    frame.f_88 = 3;
    frame.f_7c = 0;
    frame.f_74 = 0;
    frame.f_78 = value;
    entry = (void *) GT_LOAD_FN(GenVfn_000c7668_1, GT_LOAD_P(GenVt_000c7668_obj1, ((GenObj_rem_000c7668_obj1 *) GT_LOAD_P(void, value2->f_63c_ptr))->f_0)->f_1c)(GT_LOAD_P(void, value2->f_63c_ptr), 0, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x30))), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x63c))));
    GT_LOAD_FN(GenVfn_000c7668_4, GT_LOAD_P(GenVt_000c7668_ptr, entry->f_0)->f_8)(entry, value2->f_63c, &frame.f_88);
    gen_callee_6af675_001505bc(&frame.f_c0);
    frame.f_b8 = GenNegF(frame.f_5c);
    frame.f_bc = GenAddF(frame.f_cc, 1.0f);
    frame.f_94 = '\x01';
    object5->f_0 = frame.f_60;
    object5->f_8 = frame.f_b8;
    frame.f_c0 = frame.f_60;
    if (object4 != 0)
    {
      frame.f_90 = word;
      frame.f_8c = word2;
      GT_LOAD_FN(GenVfn_000c7668_3, GT_LOAD_P(GenVt_000c7668_object4, object4->f_0)->f_18)(object4, &frame.f_c0);
    }
    if (frame.f_94 == '\0')
    {
      object5->f_4 = frame.f_b4;
    }
    else
    {
      object5->f_4 = frame.f_58;
    }
  }
  return;
}
