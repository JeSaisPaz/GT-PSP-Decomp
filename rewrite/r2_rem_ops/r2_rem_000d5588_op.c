/* GT PSP EBOOT 0x000d5588 - leaf helper */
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
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r2_rem_000d5588_op(GenObj_rem_arg0_5e66fd *value, u32 value2)
{
  GenFrame_000d5588 frame;
  void *cursor;
  GenObj_rem_000d5588_ptr *entry;
  GenObj_rem_000d5588_ptr2 *entry2;
  GenObj_rem_000d5588_ptr3 *entry3;
  u64 result;
  u32 ref;
  u32 hi_word;
  hi_word = value->f_714_u32;
  if ((value->f_710 == 0) && (hi_word == 0))
  {
    result = gen_callee_616bee_000d5c24(value, value2, value->f_90, value->f_94_u32);
    hi_word = (u32) (((u64) result) >> 0x20);
    value->f_710_u64 = result;
    if ((value2 & 0xff) == 0)
    {
      return 0;
    }
    if (value->f_94_u32 < hi_word)
    {
      label_1:
      do
      {
        do
        {
          cursor = gen_callee_dfae8c_00316844();
          if (cursor != 0)
            goto label_2;
          gen_callee_1bd57e_0032a2b8(10000);
        }
        while (value->f_94 < value->f_714);
        if (value->f_94 != value->f_714)
        {
          entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);
          goto label_3;
        }
      }
      while (value->f_90 < value->f_710);

      entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);
    }
    else
      if (value->f_94_u32 == hi_word)
    {
      if (value->f_90 < ((u32) result))
        goto label_1;
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);
    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);
    }
  }
  else
  {
    if (value->f_94_u32 < hi_word)
    {
      return 0;
    }
    if (value->f_94_u32 == hi_word)
    {
      if (value->f_90 < value->f_710)
      {
        return 0;
      }
      label_2:
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);

    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_67c);
    }
  }
  label_3:
  frame.f_4c = 0;

  entry3 = (void *) (&value->f_67c);
  frame.f_44 = 0;
  GT_STORE_P(frame.f_40 , 0);
  frame.f_3c = 0;
  frame.f_34 = 0;
  GT_STORE_P(frame.f_30 , 0);
  frame.f_2c = 0;
  frame.f_28 = 0;
  frame.f_24 = 0;
  GT_STORE_P(frame.f_48 , 0);
  GT_STORE_P(frame.f_38 , 0);
  value->f_678 = 0;
  if (entry2 != 0)
  {
    ref = entry2->f_4;
    entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_c)(entry2);
        GT_STORE_P(entry3->f_0 , 0);
      }
      else
      {
        GT_STORE_P(entry3->f_0 , 0);
      }
    }
    else
    {
      GT_STORE_P(entry3->f_0 , 0);
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40);
  value->f_680 = frame.f_44;
  entry3 = (void *) (&value->f_684);
  if (((void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40)) != GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_684))
  {
    if (GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40) != 0)
    {
      GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40)->f_4 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40)->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, entry3->f_0);
    if (entry == 0)
    {
      label_4:
      GT_STORE_P(entry3->f_0_ptr1 , entry2);

    }
    else
    {
      ref = entry->f_4;
      entry->f_4 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_8)(entry);
        ref = entry->f_8;
        entry->f_8 = ref - 1;
        if (ref == 1)
        {
          GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_c)(entry);
          goto label_4;
        }
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40));
      }
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38);
  value->f_688 = frame.f_3c;
  entry3 = (void *) (&value->f_68c);
  if (((void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38)) != GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_68c))
  {
    if (GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38) != 0)
    {
      GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38)->f_4 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38)->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, entry3->f_0);
    if (entry == 0)
    {
      label_5:
      GT_STORE_P(entry3->f_0_ptr1 , entry2);

    }
    else
    {
      ref = entry->f_4;
      entry->f_4 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_8)(entry);
        ref = entry->f_8;
        entry->f_8 = ref - 1;
        if (ref == 1)
        {
          GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_c)(entry);
          goto label_5;
        }
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38));
      }
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30);
  entry3 = (void *) (&value->f_694);
  value->f_690 = frame.f_34;
  if (((void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30)) == GT_LOAD_P(GenObj_rem_000d5588_ptr3, value->f_694))
    goto label_6;
  if (GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30) != 0)
  {
    GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30)->f_4 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30)->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, entry3->f_0);
  if (entry != 0)
  {
    ref = entry->f_4;
    entry->f_4 = ref - 1;
    if (ref != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30));
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_8)(entry);
    ref = entry->f_8;
    entry->f_8 = ref - 1;
    if (ref != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  label_6:
  gen_callee_27753a_0038c024(((void *) value) + 0x698, &frame.f_2c);

  gen_callee_01936d_0038be44(frame.f_2c, frame.f_28, frame.f_50);
  if (frame.f_2c != 0)
  {
    gen_callee_9c76c8_00331254(frame.f_2c);
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30);
  if ((GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30) != 0) && ((ref = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30)->f_4, GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30)->f_4 = ref - 1, ref == 1)))
  {
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_obj1, ((GenObj_rem_000d5588_obj1 *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30))->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_30));
    ref = entry2->f_8;
    entry2->f_8 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_c)(entry2);
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38);
  if ((GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38) != 0) && ((ref = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38)->f_4, GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38)->f_4 = ref - 1, ref == 1)))
  {
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_obj2, ((GenObj_rem_000d5588_obj2 *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38))->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_38));
    ref = entry2->f_8;
    entry2->f_8 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_c)(entry2);
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40);
  if ((GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40) != 0) && ((ref = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40)->f_4, GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40)->f_4 = ref - 1, ref == 1)))
  {
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_obj3, ((GenObj_rem_000d5588_obj3 *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40))->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_40));
    ref = entry2->f_8;
    entry2->f_8 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_c)(entry2);
    }
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48);
  if ((GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48) != 0) && ((ref = GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48)->f_4, GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48)->f_4 = ref - 1, ref == 1)))
  {
    GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_obj4, ((GenObj_rem_000d5588_obj4 *) GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48))->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000d5588_ptr2, frame.f_48));
    ref = entry2->f_8;
    entry2->f_8 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000d5588_1, GT_LOAD_P(GenVt_000d5588_ptr2, entry2->f_0)->f_c)(entry2);
    }
  }
  value->f_710 = 0;
  value->f_714_u32 = 0;
  return 1;
}
