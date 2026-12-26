/* GT PSP EBOOT 0x000d5178 - leaf helper */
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

u32 r2_rem_000d5178_op(GenObj_rem_arg0_29d931 *value, u32 value2)
{
  GenFrame_000d5178 frame;
  GenObj_rem_000d5178_ptr3 *entry;
  GenObj_rem_000d5178_tmp *entry2;
  void *cursor;
  GenObj_rem_000d5178_ptr3 *entry3;
  s64 state;
  s32 st;
  s32 v;
  u32 off;
  st = value->f_70c;
  if ((value->f_708_u32 == 0) && (st == 0))
  {
    off = 0;
    do
    {
      entry2 = (GenObj_rem_000d5178_tmp *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000d5178_tmp, value->f_c0) + off);
      off = off + 0x2f8;
      entry2->f_10 = 0;
    }
    while (off != 0xbe0);
    state = gen_callee_616bee_000d5c24(value, value2, value->f_90_u32, value->f_94_u32);
    value->f_708 = state;
    if ((value2 & 0xff) == 0)
    {
      return 0;
    }
    if (value->f_90 < state)
    {
      while (cursor = gen_callee_dfae8c_00316844(), cursor == 0)
      {
        gen_callee_1bd57e_0032a2b8(10000);
        if ((value->f_70c <= value->f_94) && ((value->f_94 != value->f_70c) ||
            (value->f_708_u32 <= value->f_90_u32)))
          break;
      }
    }
  }
  else
  {
    if (value->f_94 < st)
    {
      return 0;
    }
    if ((value->f_94 == st) && (value->f_90_u32 < value->f_708_u32))
    {
      return 0;
    }
  }
  frame.f_40 = 0;
  frame.f_3c = 0;
  frame.f_38 = 0;
  frame.f_34 = 0;
  GT_STORE_P(frame.f_30 , 0);
  frame.f_2c = 0;
  GT_STORE_P(frame.f_28 , 0);
  frame.f_4c = value->f_65c;
  frame.f_48 = value->f_660;
  frame.f_44 = value->f_664;
  value->f_65c_u32 = 0;
  value->f_660 = 0;
  value->f_664 = 0;
  gen_callee_01936d_0038be44((u32) frame.f_4c, frame.f_48, frame.f_4f);
  if (frame.f_4c != 0)
  {
    gen_callee_08a98b_00331254((u32) frame.f_4c, &frame.f_40);
  }
  gen_callee_ca19e2_0038c024(&value->f_65c, &frame.f_40);
  entry = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30);
  value->f_668 = frame.f_34;
  if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30) != GT_LOAD_P(GenObj_rem_000d5178_ptr3, value->f_66c))
  {
    if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30) != 0)
    {
      GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30)->f_4 = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30)->f_4 + 1;
    }
    entry3 = GT_LOAD_P(GenObj_rem_000d5178_ptr3, value->f_66c);
    if (entry3 == 0)
    {
      label_2:
      GT_STORE_P(value->f_66c , entry);
    }
    else
    {
      v = entry3->f_4;
      entry3->f_4 = v - 1;
      if (v == 1)
      {
        GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry3->f_0)->f_8)(entry3);
        v = entry3->f_8;
        entry3->f_8 = v - 1;
        if (v == 1)
        {
          GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry3->f_0)->f_c)(entry3);
          goto label_2;
        }
        GT_STORE_P(value->f_66c , entry);
      }
      else
      {
        GT_STORE_P(value->f_66c , GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30));
      }
    }
  }
  entry = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28);
  value->f_670 = frame.f_2c;
  if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28) == GT_LOAD_P(GenObj_rem_000d5178_ptr3, value->f_674))
    goto label_1;
  if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28) == 0)
  {
    entry3 = GT_LOAD_P(GenObj_rem_000d5178_ptr3, value->f_674);
  }
  else
  {
    GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28)->f_4 = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28)->f_4 + 1;
    entry3 = GT_LOAD_P(GenObj_rem_000d5178_ptr3, value->f_674);
  }
  if (entry3 != 0)
  {
    v = entry3->f_4;
    entry3->f_4 = v - 1;
    if (v != 1)
    {
      GT_STORE_P(value->f_674 , GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28));
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry3->f_0)->f_8)(entry3);
    v = entry3->f_8;
    entry3->f_8 = v - 1;
    if (v != 1)
    {
      GT_STORE_P(value->f_674 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry3->f_0)->f_c)(entry3);
  }
  GT_STORE_P(value->f_674 , entry);
  label_1:
  entry = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28);
  if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28) != 0)
  {
    v = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28)->f_4;
    GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28)->f_4 = v - 1;
    if (v == 1)
    {
      GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28)->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_28));
      v = entry->f_8;
      entry->f_8 = v - 1;
      if (v == 1)
      {
        GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry->f_0)->f_c)(entry);
      }
    }
  }
  entry = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30);
  if (GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30) != 0)
  {
    v = GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30)->f_4;
    GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30)->f_4 = v - 1;
    if (v == 1)
    {
      GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30)->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5178_ptr3, frame.f_30));
      v = entry->f_8;
      entry->f_8 = v - 1;
      if (v == 1)
      {
        GT_LOAD_FN(GenVfn_000d5178_1, GT_LOAD_P(GenVt_000d5178_ptr2, entry->f_0)->f_c)(entry);
      }
    }
  }
  gen_callee_01936d_0038be44((u32) frame.f_40, frame.f_3c, &frame.f_50);
  if (frame.f_40 != 0)
  {
    gen_callee_9c76c8_d5178_00331254((u32) frame.f_40);
  }
  value->f_708_u32 = 0;
  value->f_70c_u32 = 0;
  return 1;
}
