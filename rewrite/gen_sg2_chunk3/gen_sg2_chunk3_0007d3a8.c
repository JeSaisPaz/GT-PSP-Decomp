/* GT PSP EBOOT 0x0007d3a8 - leaf helper */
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

void gen_sg2_chunk3_0007d3a8(GenObj_sg2_chunk3_arg0_7c6f87 *value, GenObj_sg2_chunk3_arg1_b93f86 *object2)
{
  GenFrame_0007d3a8 frame;
  s32 state;
  GenObj_sg2_chunk3_0007d3a8_ptr *entry;
  GenObj_sg2_chunk3_0007d3a8_tmp2 *entry2;
  u32 result;
  float fvalue;
  float fvalue2;
  s32 state2;
  entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, value->f_c);
  result = value->f_8;
  if ((entry2->f_38 << 0x1e) < 0)
  {
    state = gen_callee_72e781_00067120(gt_ptr_from_u32(result));
    if (state != 0)
    {
      return;
    }
    state = gen_callee_001723_00067aec(result);
    if (state != 0)
    {
      return;
    }
    entry2->f_38_u32 = entry2->f_38_u32 & 0xfffffffd;
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_0007d3a8_2, GT_LOAD_P(GenVt_0007d3a8_object2, object2->f_0)->f_1c)(object2);
  fvalue2 = (float) gen_callee_c266cc_000670f8(value->f_8);
  if (GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, value->f_c)->f_30 == 0)
  {
    return;
  }
  state2 = gen_callee_40014e_000f8080(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0xc)))) + 0x30))));
  if (state2 == 0)
  {
    return;
  }
  frame.f_ac = 0;
  frame.f_a8 = 0;
  frame.f_a4 = 0;
  frame.f_a0 = 0;
  GT_STORE_P(frame.f_9c , 0);
  frame.f_98 = 0;
  GT_STORE_P(frame.f_94 , 0);
  frame.f_68 = 0;
  GT_STORE_P(frame.f_64 , 0);
  frame.f_60 = 0;
  GT_STORE_P(frame.f_5c , 0);
  frame.f_58 = 0;
  GT_STORE_P(frame.f_54 , 0);
  frame.f_50 = 0;
  GT_STORE_P(frame.f_4c , 0);
  frame.f_48 = 0;
  frame.f_44 = 0;
  frame.f_40 = 0;
  gen_callee_762b46_0038ad84(frame.f_bc);
  GT_STORE_P(frame.f_90 , &frame.f_ac);
  GT_STORE_P(frame.f_8c , &frame.f_68);
  frame.f_84 = 0;
  frame.f_80 = 0;
  frame.f_7c = 0;
  frame.f_78 = 0;
  frame.f_70 = 0;
  frame.f_6c = 0;
  frame.f_6b = 0;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, value->f_c)->f_30_ptr);
  GT_STORE_P(frame.f_88 , frame.f_bc);
  frame.f_74 = GenMulF(fvalue, fvalue2);
  GT_LOAD_FN(GenVfn_0007d3a8_3, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_8)(entry, &frame.f_90, (GenObj_sg2_chunk3_GenObjNest_0007d3a8_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, value->f_c)) + 32), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
  if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0)) != 0)
  {
    entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))[1];
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))[1] = (u32)(__INTPTR_TYPE__) ((void *) (((void *) entry2) + (-1)));
    if (entry2 != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, frame.f_b8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj1, ((GenObj_sg2_chunk3_0007d3a8_obj1 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0));
    entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))[2];
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))[2] = (u32)(__INTPTR_TYPE__) ((void *) (((void *) entry2) + (-1)));
    if (entry2 != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, frame.f_b8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj1, ((GenObj_sg2_chunk3_0007d3a8_obj1 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0))->f_0)->f_c)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_b0));
  }
  entry = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_ptr, frame.f_b8);
  label_1:
  if ((((u32)(__INTPTR_TYPE__) entry) != 0) && ((entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_4), GT_STORE_P(entry->f_4_ptr2 , ((void *) entry2) + (-1)), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_3, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_8)(entry, 0, 0, 0);
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr3 , ((void *) entry2) + (-1));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }

  gen_callee_01936d_0038be44(frame.f_48, frame.f_44, frame.f_bf);
  if (frame.f_48 != 0)
  {
    gen_callee_9c76c8_00331254(frame.f_48);
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c))[1] = (u32)(__INTPTR_TYPE__) ((void *) (((void *) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj2, ((GenObj_sg2_chunk3_0007d3a8_obj2 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_4c));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr3 , ((void *) entry2) + (-1));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj3, ((GenObj_sg2_chunk3_0007d3a8_obj3 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_54));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenObj_sg2_chunk3_0007d3a8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj4, ((GenObj_sg2_chunk3_0007d3a8_obj4 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_5c));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenObj_sg2_chunk3_0007d3a8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj5, ((GenObj_sg2_chunk3_0007d3a8_obj5 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_64));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenObj_sg2_chunk3_0007d3a8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj6, ((GenObj_sg2_chunk3_0007d3a8_obj6 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_94));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenObj_sg2_chunk3_0007d3a8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c);
  if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c)) != 0) && ((entry2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_obj7, ((GenObj_sg2_chunk3_0007d3a8_obj7 *) GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, frame.f_9c));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007d3a8_tmp2, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenObj_sg2_chunk3_0007d3a8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007d3a8_1, GT_LOAD_P(GenVt_0007d3a8_ptr, entry->f_0)->f_c)(entry);
    }
  }
  gen_callee_01936d_0038be44(frame.f_ac, frame.f_a8, &frame.f_c0);
  if (frame.f_ac != 0)
  {
    gen_callee_9c76c8_00331254(frame.f_ac);
  }
  return;
}
