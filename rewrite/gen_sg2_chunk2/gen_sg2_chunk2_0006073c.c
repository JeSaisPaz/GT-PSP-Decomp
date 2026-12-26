/* GT PSP EBOOT 0x0006073c - leaf helper */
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

void gen_sg2_chunk2_0006073c(GenObj_sg2_chunk2_arg0_59315e *value)
{
  GenFrame_0006073c frame;
  GenObj_sg2_chunk2_0006073c_ptr *entry;
  s32 offset;
  GenObj_sg2_chunk2_0006073c_ptr2 *entry2;
  GenObj_sg2_chunk2_0006073c_ptr3 *entry3;
  GenObj_sg2_chunk2_0006073c_obj1 *cursor;
  frame.f_40 = 0;
  frame.f_3c = 0;
  frame.f_38 = 0;
  frame.f_34 = 0;
  GT_STORE_P(frame.f_30 , 0);
  frame.f_2c = 0;
  GT_STORE_P(frame.f_28 , 0);
  if ((&value->f_44a0) == (&frame.f_40))
    goto label_1;
  frame.f_4c = value->f_44a0;
  frame.f_48 = value->f_44a4;
  frame.f_44 = value->f_44a8;
  value->f_44a0_u32 = 0;
  value->f_44a4 = 0;
  value->f_44a8 = 0;
  gen_callee_01936d_0038be44(frame.f_4c, frame.f_48, frame.f_4f);
  if (frame.f_4c != 0)
  {
    gen_callee_08a98b_00331254(frame.f_4c, &frame.f_40);
  }
  gen_callee_ca19e2_0038c024(&value->f_44a0, &frame.f_40);
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30);
  value->f_44ac = frame.f_34;
  entry3 = (void *) (&value->f_44b0);
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30)) != GT_LOAD_P(GenObj_sg2_chunk2_0006073c_ptr3, value->f_44b0))
  {
    if ((GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30)) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30))[1] + 1;
    }
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_ptr, entry3->f_0_ptr1);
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
        GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr2, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_2;
        }
        GT_STORE_P(entry3->f_0_ptr2 , entry);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr3 , (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30));
      }
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28);
  entry3 = (void *) (&value->f_44b8);
  value->f_44b4 = frame.f_2c;
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28)) == GT_LOAD_P(GenObj_sg2_chunk2_0006073c_ptr3, value->f_44b8))
    goto label_1;
  if ((GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28)) == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_ptr, entry3->f_0_ptr1);
  }
  else
  {
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28))[1] + 1;
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_ptr, entry3->f_0_ptr1);
  }
  if ((entry2) != 0)
  {
    offset = entry2->f_4;
    entry2->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr3 , (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28));
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr2, entry2->f_0)->f_8)(entry2);
    offset = entry2->f_8;
    entry2->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr2 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr2, entry2->f_0)->f_c)(entry2);
  }
  GT_STORE_P(entry3->f_0_ptr2 , entry);
  label_1:
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28);

  if (((GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_obj1, ((GenObj_sg2_chunk2_0006073c_obj1 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_28));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30);
  if (((GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30)) != 0) && ((offset = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30))[1] = (u32) (offset - 1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_obj2, ((GenObj_sg2_chunk2_0006073c_obj2 *) GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk2_0006073c_obj1, frame.f_30));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0006073c_1, GT_LOAD_P(GenVt_0006073c_ptr, entry->f_0)->f_c)(entry);
    }
  }
  gen_callee_01936d_0038be44(frame.f_40, frame.f_3c, &frame.f_50);
  if (frame.f_40 != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) frame.f_40));
  }
  gen_callee_b4a87e_0015e75c(((void *) value) + 0x4490);
  return;
}
