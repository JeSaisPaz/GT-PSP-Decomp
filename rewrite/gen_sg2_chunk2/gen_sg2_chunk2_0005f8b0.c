/* GT PSP EBOOT 0x0005f8b0 - leaf helper */
#include "gen_sg2_chunk2.h"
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

void gen_sg2_chunk2_0005f8b0(GenObj_sg2_chunk2_arg0_635c14 *value)
{
  GenFrame_0005f8b0 frame;
  s32 offset;
  GenObj_sg2_chunk2_0005f8b0_ptr *entry;
  GenObj_sg2_chunk2_0005f8b0_ptr2 *entry2;
  GenObj_sg2_chunk2_0005f8b0_ptr3 *entry3;
  GenObj_sg2_chunk2_0005f8b0_obj1 *cursor;
  entry3 = (void *) (&value->f_44e0);
  entry = GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr, value->f_44e0);
  frame.f_4c = 0;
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
  value->f_44dc = 0;
  if ((entry) != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_c)(entry);
        GT_STORE_P(entry3->f_0_ptr1 , 0);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , 0);
      }
    }
    else
    {
      GT_STORE_P(entry3->f_0_ptr1 , 0);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40);
  value->f_44e4 = frame.f_44;
  entry3 = (void *) (&value->f_44e8);
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40)) != GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr3, value->f_44e8))
  {
    if ((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40)) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40))[1] + 1;
    }
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr, entry3->f_0_ptr1);
    if ((entry2) == 0)
    {
      label_1:
      GT_STORE_P(entry3->f_0_ptr2 , entry);

    }
    else
    {
      offset = entry2->f_4;
      entry2->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_1;
        }
        GT_STORE_P(entry3->f_0_ptr2 , entry);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr3 , (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40));
      }
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38);
  value->f_44ec = frame.f_3c;
  entry3 = (void *) (&value->f_44f0);
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38)) != GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr3, value->f_44f0))
  {
    if ((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38)) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38))[1] + 1;
    }
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr, entry3->f_0_ptr1);
    if ((entry2) == 0)
    {
      label_2:
      GT_STORE_P(entry3->f_0_ptr2 , entry);

    }
    else
    {
      offset = entry2->f_4;
      entry2->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_2;
        }
        GT_STORE_P(entry3->f_0_ptr2 , entry);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr3 , (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38));
      }
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30);
  entry3 = (void *) (&value->f_44f8);
  value->f_44f4 = frame.f_34;
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30)) == GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr3, value->f_44f8))
    goto label_3;
  if ((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30)) != 0)
  {
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30))[1] + 1;
  }
  entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_ptr, entry3->f_0_ptr1);
  if ((entry2) != 0)
  {
    offset = entry2->f_4;
    entry2->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr3 , (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30));
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_8)(entry2);
    offset = entry2->f_8;
    entry2->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr2 , entry);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr2, entry2->f_0)->f_c)(entry2);
  }
  GT_STORE_P(entry3->f_0_ptr2 , entry);
  label_3:
  gen_callee_27753a_0038c024(((void *) value) + 0x44fc, &frame.f_2c);

  gen_callee_01936d_0038be44(frame.f_2c, frame.f_28, frame.f_50);
  if (frame.f_2c != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) frame.f_2c));
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30);
  if (((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_obj1, ((GenObj_sg2_chunk2_0005f8b0_obj1 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_30));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38);
  if (((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_obj2, ((GenObj_sg2_chunk2_0005f8b0_obj2 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_38));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40);
  if (((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_obj3, ((GenObj_sg2_chunk2_0005f8b0_obj3 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_40));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48);
  if (((GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_obj4, ((GenObj_sg2_chunk2_0005f8b0_obj4 *) GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0005f8b0_obj1, frame.f_48));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0005f8b0_1, GT_LOAD_P(GenVt_0005f8b0_ptr, entry->f_0)->f_c)(entry);
    }
  }
  gen_callee_b4a87e_0015e75c(((void *) value) + 0x44cc);
  return;
}
