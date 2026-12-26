/* GT PSP EBOOT 0x000cd3e0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r2_rem_000cd3e0_op(GenObj_rem_arg0_979f04 *object, u32 value2, GenObj_rem_arg2_b2fbb5 *value3, u32 value4)
{
  GenFrame_000cd3e0 frame;
  GenObj_rem_000cd3e0_ptr *entry;
  GenObj_rem_000cd3e0_tmp *entry2;
  s32 entry_cnt;
  GenObj_rem_000cd3e0_ptr2 *entry3;
  s32 offset;
  s32 word;
  s32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  offset2 = 0;
  entry = gen_callee_42ab6c_000d8d28(value3, value2);
  entry_cnt = GT_LOAD_FN(GtFn_GenVt_000cd3e0_ptr_f_8c, GT_LOAD_P(GenVt_000cd3e0_ptr, entry->f_0)->f_8c)(entry);
  frame.f_80 = GenBitsF32((u32) 0);
  frame.f_7c = GenBitsF32((u32) 0);
  frame.f_78 = GenBitsF32((u32) 0);
  entry3 = (void *) GT_LOAD_FN(GenVfn_000cd3e0_1, GT_LOAD_P(GenVt_000cd3e0_obj1, ((GenObj_rem_000cd3e0_obj1 *) GT_LOAD_P(GenObj_rem_000cd3e0_ptr2, value3->f_14c))->f_0)->f_2c)(GT_LOAD_P(GenObj_rem_000cd3e0_ptr2, value3->f_14c));
  frame.f_50 = value3->f_61c;
  if (0 < entry_cnt)
  {
    offset = 0;
    do
    {
      word = offset + 1;
      offset = GT_LOAD_FN(GenVfn_000cd3e0_2, GT_LOAD_P(GenVt_000cd3e0_ptr, entry->f_0)->f_94)(entry, offset);
      offset2 = offset2 + ((u32) (offset != 0));
      offset = word;
    }
    while (entry_cnt != word);
  }
  GT_LOAD_FN(GenVfn_000cd3e0_3, GT_LOAD_P(GenVt_000cd3e0_ptr2, entry3->f_0)->f_34)(entry3, &frame.f_80);
  GT_LOAD_FN(GenVfn_000cd3e0_3, GT_LOAD_P(GenVt_000cd3e0_ptr2, entry3->f_0)->f_3c)(entry3, &frame.f_7c);
  GT_LOAD_FN(GenVfn_000cd3e0_3, GT_LOAD_P(GenVt_000cd3e0_ptr2, entry3->f_0)->f_40)(entry3, &frame.f_78);
  frame.f_80 = gen_callee_7a5f37_000f70c8(frame.f_80, value4);
  frame.f_7c = gen_callee_7a5f37_000f70c8(frame.f_7c, value4);
  frame.f_78 = gen_callee_7a5f37_000f70c8(frame.f_78, value4);
  fvalue = (float) gen_callee_1be465_000f7100(frame.f_80, object->f_0, value4, 0);
  fvalue2 = (float) gen_callee_1be465_000f7100(frame.f_78, object->f_0, value4, 0);
  switch (object->f_54)
  {
    default:
      if (offset2 == 0)
    {
      return;
    }
      offset = gen_callee_4a3be8_000f7144(frame.f_80, object->f_4, object->f_0, value4);
      if ((offset < 1) && ((offset = gen_callee_4a3be8_000f7144(frame.f_7c, object->f_4, object->f_0, value4), (-1) < offset)))
    {
      if (entry_cnt == offset2)
      {
        fvalue3 = (float) gen_callee_1be465_000f7100(frame.f_7c, frame.f_80, value4, 0);
        fvalue4 = (float) gen_callee_1be465_000f7100(object->f_0, frame.f_80, value4, 0);
        if ((fvalue4 < fvalue3) && (0.0f < fvalue4))
          goto label_1;
      }
      if (offset2 < 1)
      {
        return;
      }
      gen_callee_ecd034_fixdd2f9b_000cf90c(object->f_0, 0, frame.f_50, frame.f_74, frame.f_68, 6);
      entry2 = (void *) GT_LOAD_FN(GenVfn_000cd3e0_1, GT_LOAD_P(GenVt_000cd3e0_ptr, entry->f_0)->f_3c)(entry);
      fvalue3 = (float) gen_callee_4514e8_000cede0(GenSubF(entry2->f_4, frame.f_64), frame.f_50);
      if (GenAbsF(fvalue2) <= GenAbsF(fvalue))
      {
        return;
      }
      if (GenAbsF(fvalue3) <= 1.3962635f)
      {
        return;
      }
    }
      label_1:
    object->f_54 = 1;

      break;

    case 2:
      entry2 = gen_callee_1721ef_000ccf38(object, value2, value3);
      if (entry2 != 0)
    {
      object->f_54 = 3;
    }
      entry2 = gen_callee_552419_000f7144(frame.f_78, object->f_4, object->f_0, value4);
      if (entry2 == 0)
    {
      if ((offset2 == 0) && ((object->f_54 = 5, GenAbsF(fvalue) < GenAbsF(fvalue2))))
      {
        object->f_54 = 6;
      }
    }
    else
    {
      object->f_54 = 5;
    }
      break;

    case 3:
      object->f_54 = 4;
      break;

    case 4:
      entry2 = gen_callee_1721ef_000ccf38(object, value2, value3);
      if (entry2 != 0)
    {
      return;
    }

    case 1:
      object->f_54 = 2;
      break;

    case 5:

    case 6:
      object->f_54 = 0;

  }

  return;
}
