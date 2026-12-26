/* GT PSP EBOOT 0x0007cd70 - leaf helper */
#include "gen_sg2_chunk3.h"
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

u32 gen_sg2_chunk3_0007cd70(GenVtObj_sg2_chunk3_004c0264 *object, u32 value2)
{
  GenFrame_0007cd70 frame;
  GenVtObj_sg2_chunk3_004c0264 *entry;
  u32 result;
  u32 result2;
  s32 offset;
  GenVtObj_sg2_chunk3_004c0264 *entry2;
  GenVtObj_sg2_chunk3_004c0264 *entry3;
  GenVtObj_sg2_chunk3_004c0264 *entry4;
  offset = object->f_0_s32;
  if (offset < 1)
  {
    return 0;
  }
  if (offset < 2)
  {
    if (object->f_30 == 0)
    {
      return 0;
    }
    offset = gen_callee_40014e_000f8080(gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x30))));
    if (offset == 0)
    {
      return 0;
    }
    result = gen_callee_b93134_00066fa8(value2);
    result2 = gen_callee_723618_000f81b4(GT_LOAD_P(void, object->f_30_ptr));
    gen_callee_10f227_00078c34(result, result2);
    object->f_0_s32 = 0;
    object->f_38 = object->f_38 | 1;
    gen_callee_51d7bc_00067af8(value2);
    return 1;
  }
  object->f_0_s32 = offset + (-1);
  if ((offset + (-1)) != 1)
  {
    return 0;
  }
  frame.f_38 = 0x800000;
  frame.f_34 = 0xf0000;
  gen_callee_9d6b60_0015f418(&frame.f_30, &frame.f_38);
  entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c);
  entry4 = (void *) (&object->f_10);
  object->f_c = frame.f_30;
  if (((void *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c)) != ((void *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, object->f_10)))
  {
    if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c)) != 0)
    {
      ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c))[1]) + 1));
    }
    entry2 = (void *) GT_LOAD_P(void, entry4->f_0_ptr5);
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
    {
      label_1:
      entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) entry3;

    }
    else
    {
      offset = entry2->f_4;
      entry2->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr2, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_1;
        }
        entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) entry3;
      }
      else
      {
        entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c);
      }
    }
  }
  entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24);
  object->f_14 = frame.f_28;
  entry4 = (void *) (&object->f_18);
  if (((void *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24)) != ((void *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, object->f_18)))
  {
    if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24)) == 0)
    {
      entry2 = (void *) GT_LOAD_P(void, entry4->f_0_ptr5);
    }
    else
    {
      ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24))[1]) + 1));
      entry2 = (void *) GT_LOAD_P(void, entry4->f_0_ptr5);
    }
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
    {
      label_2:
      entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) entry3;

    }
    else
    {
      offset = entry2->f_4;
      entry2->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr2, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_2;
        }
        entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) entry3;
      }
      else
      {
        entry4->f_0_s32 = (s32)(__INTPTR_TYPE__) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24);
      }
    }
    entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_24);
  }
  if (((u32)(__INTPTR_TYPE__) entry3) != 0)
  {
    offset = entry3->f_4;
    entry3->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_8)(entry3);
    offset = entry3->f_8;
    entry3->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_c)(entry3);
  }
  entry3 = GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_2c);
  label_3:
  if ((((u32)(__INTPTR_TYPE__) entry3) != 0) && ((offset = entry3->f_4, entry3->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_8)(entry3);
    offset = entry3->f_8;
    entry3->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_c)(entry3);
    }
  }

  entry = gen_callee_0c0786_0035e344(0x18);
  GT_STORE_P(entry->f_0_ptr4 , gen_tbl_004c0200);
  GT_STORE_P(entry->f_c_ptr1 , gen_tbl_004c0264);
  GT_STORE_P(entry->f_8_ptr1 , gen_tbl_004c0250);
  entry->f_4_u32 = 0;
  entry->f_10_u32 = 0;
  entry->f_14_u32 = 0;
  GT_STORE_P(frame.f_3c , gen_callee_0c0786_0035e344(0x10));
  GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_3c)->f_0_u32 = (s32)(__INTPTR_TYPE__) gen_tbl_004bd3a8;
  ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_3c))[1] = (u32)(__INTPTR_TYPE__) ((GenVtObj_sg2_chunk3_004c0264 *) 1);
  ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_3c))[3] = (u32)(__INTPTR_TYPE__) ((GenVtObj_sg2_chunk3_004c0264 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) entry));
  ((u32 *) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_3c))[2] = (u32)(__INTPTR_TYPE__) ((GenVtObj_sg2_chunk3_004c0264 *) 1);
  gen_callee_aceece_0038a380(&frame.f_3c, entry, entry);
  entry3 = (void *) GT_LOAD_P(void, object->f_34_ptr);
  object->f_34 = (s32)(__INTPTR_TYPE__) GT_LOAD_P(GenVtObj_sg2_chunk3_004c0264, frame.f_3c);
  object->f_30 = (s32)(__INTPTR_TYPE__) entry;
  GT_STORE_P(frame.f_3c , entry3);
  if (((u32)(__INTPTR_TYPE__) entry3) != 0)
  {
    offset = entry3->f_4;
    entry3->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_8)(entry3);
      offset = entry3->f_8;
      entry3->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0007cd70_1, GT_LOAD_P(GenVt_0007cd70_ptr3, entry3->f_0_ptr1)->f_c)(entry3);
        entry = (void *) GT_LOAD_P(void, object->f_30_ptr);
      }
      else
      {
        entry = (void *) GT_LOAD_P(void, object->f_30_ptr);
      }
    }
    else
    {
      entry = (void *) GT_LOAD_P(void, object->f_30_ptr);
    }
  }
  offset = gen_callee_54ff92_000f9508(entry, &object->f_c, ((void *) object) + 0x20);
  if (offset == 0)
  {
    object->f_0_s32 = 0;
    gen_callee_51d7bc_00067af8(value2);
    return 0;
  }
  return 0;
}
