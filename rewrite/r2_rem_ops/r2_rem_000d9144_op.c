/* GT PSP EBOOT 0x000d9144 - leaf helper */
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

void r2_rem_000d9144_op(GenObj_rem_arg0_d45fb0 *value, s32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_000d9144 frame;
  u64 duration;
  u8 word;
  GenObj_rem_000d9144_tmp *handle;
  void *handle2;
  void *handle3;
  void *handle4;
  u32 result;
  GenObj_rem_000d9144_ptr *entry;
  u32 result2;
  s32 word2;
  GenObj_rem_000d9144_tmp8 *entry2;
  void *handle5;
  s64 state;
  void *entry3;
  u32 result3;
  void *handle6;
  s32 count;
  s32 got;
  s32 minv;
  s32 h6;
  frame.f_48 = value4 & 0xff;
  frame.f_44 = value5 & 0xff;
  entry2 = ((void *) GT_LOAD_P(GenObj_rem_000d9144_tmp8, value->f_c0)) + (value2 * 0x2f8);
  gen_callee_282a49_000e3f1c(entry2);
  entry3 = gen_callee_63fb0a_000e4920(entry2, frame.f_48);
  if (entry3 == 0)
  {
    return;
  }
  handle5 = ((void *) value) + 4;
  handle2 = gen_callee_baf16c_000d2358(handle5);
  frame.f_4c = gen_callee_8f9bdc_000f4d58(value->f_14c, value2);
  frame.f_50 = (u32) (entry2->f_1c == 1);
  entry3 = gen_callee_bf28dd_000d22fc(handle5);
  word = 1;
  if ((entry3 != 0) && ((word = 0, GT_LOAD_P(GenObj_rem_GenObjNest_000d9144_1, value->f_130)->f_18 != '\0')))
  {
    word = 1;
  }
  if (((frame.f_50 != 0) && (value->f_640 != 0)) && (gen_callee_f87480_000e0860(GT_LOAD_P(void, value->f_640_ptr), value2) != 0))
  {
    word = 1;
  }
  gen_callee_e1b399_000cef9c(frame.f_7c);
  if ((frame.f_50 == 0) || word)
  {
    handle2 = gen_callee_baf16c_000d2358(handle5);
    if (handle2 == ((void *) 2))
    {
      entry3 = gen_callee_bf28dd_000d22fc(handle5);
      handle2 = (void *) 2;
      if (entry3 == ((void *) 1))
      {
        entry3 = gen_callee_fd4856_000d72c8(value, value2);
        handle2 = (void *) 1;
        if (entry3 != 0)
        {
          handle2 = (void *) 2;
        }
      }
      label_1:
      if (((handle2 == ((void *) 10)) || (handle2 == ((void *) 0xd))) || (handle2 == ((void *) 0xe)))
        goto label_2;

      if (handle2 == ((void *) 2))
      {
        gen_callee_80e281_000e4a44(entry2, 3);
        value3 = gen_callee_46a702_000e3f14(entry2);
      }
      else
      {
        gen_callee_80e281_000e4a44(entry2, 7);
      }
      handle4 = GT_LOAD_P(void, value->f_620);
    }
    else
    {
      if (handle2 != 0)
        goto label_1;
      label_2:
      gen_callee_c244e8_000e4a44(entry2, 1);

      handle4 = GT_LOAD_P(void, value->f_620);
    }
    gen_callee_2d595b_000d014c(frame.f_a0, handle4, value3, handle2);
    gen_callee_206291_000cefc8(frame.f_7c, frame.f_a0);
    gen_callee_cf6f0b_000e3fa4(entry2, frame.f_7c, frame.f_70);
    count = frame.f_60;
  }
  else
  {
    gen_callee_4b91c5_000e3fec(entry2, frame.f_7c, frame.f_70);
    count = 0;
  }
  gen_callee_2fab63_000e4cc0(entry2);
  *((u8 *) (((void *) GT_LOAD_P(void, value->f_598)) + (value2 * 8))) = 1;
  if (frame.f_48 == 0)
  {
    GT_LOAD_FN(GenVfn_000d9144_1, GT_LOAD_P(GenVt_000d9144_obj1, ((GenObj_rem_000d9144_obj1 *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148))->f_0)->f_24)(GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148), value2);
    handle3 = GT_LOAD_P(GenObj_rem_GenObjNest_000d9144_1, value->f_130);
  }
  else
  {
    handle3 = GT_LOAD_P(GenObj_rem_GenObjNest_000d9144_1, value->f_130);
  }
  entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148);
  (void) word2;
  h6 = *((s32 *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000d9144_tmp8, value->f_c0) + (s32) (*((s8 *) ((char *) GT_LOAD_P(GenObj_rem_GenObjNest_000d9144_1, value->f_130) + value2 + 0x54))) * 0x2f8 + 0x1c));
  result3 = gen_callee_bbee06_000d90e4(value, value2);
  GT_LOAD_FN(GenVfn_000d9144_5, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_30)(entry, value2, frame.f_7c, frame.f_70, h6 == 1, result3, frame.f_4c, value->f_5d0);
  if (handle2 == ((void *) 0xc))
  {
    handle4 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
  }
  else
  {
    if (0 < count)
    {
      got = GT_LOAD_FN(GenVfn_000d9144_4, GT_LOAD_P(GenVt_000d9144_obj2, ((GenObj_rem_000d9144_obj2 *) GT_LOAD_P(void, value->f_14c_ptr))->f_0)->f_34)(frame.f_64, GT_LOAD_P(void, value->f_14c_ptr), value2);
      if (got < count)
      {
        minv = got;
      }
      else
      {
        minv = count;
      }
      if (0 < got)
      {
        count = minv;
      }
      GT_LOAD_FN(GenVfn_000d9144_2, GT_LOAD_P(GenVt_000d9144_obj1, ((GenObj_rem_000d9144_obj1 *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148))->f_0)->f_44)(GenMulF((float) count, 0.2777778f), GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148), value2);
    }
    handle4 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
  }
  entry3 = gen_callee_cc7602_000f4d58(handle4, value2);
  if (entry3 != 0)
  {
    ((GenObj_rem_000d9144_tmp *) (void *) entry3)->f_10 = 0;
  }
  entry = (void *) GT_LOAD_P(void, entry2->f_c_ptr);
  gen_callee_78a630_000d6704(value, value2);
  gen_callee_b4b7e3_000d674c(value, value2);
  if (entry2->f_1fc < (-1))
  {
    GT_LOAD_FN(GenVfn_000d9144_6, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_60)(entry);
    gen_callee_b5f6b2_000d6964(value, value2);
    handle4 = GT_LOAD_P(void, value->f_14);
  }
  else
  {
    handle4 = GT_LOAD_P(void, value->f_14);
  }
  result2 = value->f_618;
  result3 = gen_callee_92e24c_000fa518(handle4);
  entry3 = gen_callee_bf28dd_000d22fc(handle5);
  result = 1;
  if (entry3 != ((void *) 1))
  {
    entry3 = gen_callee_bf28dd_000d22fc(handle5);
    result = 0;
    if (entry3 == ((void *) 2))
    {
      result = 1;
    }
  }
  gen_callee_7f0458_000e5054(frame.f_64, entry2, result2, result3, result);
  if (frame.f_48 == 0)
  {
    GT_LOAD_FN(GenVfn_000d9144_1, GT_LOAD_P(GenVt_000d9144_obj2, ((GenObj_rem_000d9144_obj2 *) GT_LOAD_P(void, value->f_14c_ptr))->f_0)->f_8)(GT_LOAD_P(void, value->f_14c_ptr), value2);
    entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc);
    if (entry == 0)
    {
      handle4 = GT_LOAD_P(void, value->f_14);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_000d9144_1, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_14)(entry, value2);
    handle = (void *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc);
  }
  else
  {
    handle = (void *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc);
  }
  if (handle == 0)
  {
    handle4 = GT_LOAD_P(void, value->f_14);
  }
  else
  {
    result3 = gen_callee_a1993a_000d0cb8(handle5);
    entry = gen_callee_dad83b_000d6588(value, value2);
    if (((frame.f_50 == 0) && (entry != 0)) && ((handle = (void *) GT_LOAD_FN(GenVfn_000d9144_7, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_58)(entry), handle != 0)))
    {
      entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc);
    }
    else
    {
      result3 = 0;
      entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc);
    }
    GT_LOAD_FN(GenVfn_000d9144_8, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_28)(entry, value2, result3);
    GT_LOAD_FN(GenVfn_000d9144_1, GT_LOAD_P(GenVt_000d9144_obj3, ((GenObj_rem_000d9144_obj3 *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc))->f_0)->f_20)(GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_5cc), value2);
    handle4 = GT_LOAD_P(void, value->f_14);
  }
  label_3:
  result = gen_callee_110870_000d6a84(value);

  gen_callee_df5e0d_000e4c88(entry2, handle4, value2, result);
  entry3 = gen_callee_475a0a_000d1d34(handle5);
  if (((s32) (__INTPTR_TYPE__) entry3 == -1))
  {
    entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_134);
  }
  else
  {
    duration = gen_callee_7c902f_000d5c70(value);
    gen_callee_96c476_000e44b8(entry2, 0, (u32) duration, (u32) (duration >> 32));
    entry = GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_134);
  }
  if ((entry != 0) && (frame.f_48 == 0))
  {
    GT_LOAD_FN(GenVfn_000d9144_9, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_10)(entry, value2, frame.f_50, entry2->f_c, frame.f_4c);
  }
  entry = gen_callee_dad83b_000d6588(value, value2);
  if (((entry != 0) && ((entry3 = gen_callee_9c1a33_000d8858(value, value2), entry3 == 0))) && ((entry3 = (void *) GT_LOAD_FN(GenVfn_000d9144_7, GT_LOAD_P(GenVt_000d9144_ptr, entry->f_0)->f_58)(entry), entry3 != 0)))
  {
    handle4 = gen_callee_9e87df_000c7fd4();
    gen_callee_bb9846_000c73a4(handle4);
  }
  entry3 = gen_callee_fcf688_000d60bc(value);
  if ((entry3 != 0) && (frame.f_44 == 0))
  {
    GT_LOAD_FN(GenVfn_000d9144_3, GT_LOAD_P(GenVt_000d9144_obj1, ((GenObj_rem_000d9144_obj1 *) GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148))->f_0)->f_3c)(GT_LOAD_P(GenObj_rem_000d9144_ptr, value->f_148), value2, entry2->f_1c == 1, entry);
  }
  return;
}
