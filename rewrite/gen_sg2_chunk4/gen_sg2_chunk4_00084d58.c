/* GT PSP EBOOT 0x00084d58 - leaf helper */
#include "gen_sg2_chunk4.h"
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

void gen_sg2_chunk4_00084d58(GenObj_sg2_chunk4_arg0_bca649 *object, u32 *object2, GenObj_sg2_chunk4_arg2_1f5437 *object3, GenObj_sg2_chunk4_arg3_1a1249 *object4, u32 value5, float fvalue6)
{
  GenFrame_00084d58 frame;
  GenObj_sg2_chunk4_00084d58_ptr *entry;
  s32 state;
  s32 state2;
  GenObj_sg2_chunk4_00084d58_ptr2 *entry2;
  s32 offset;
  s32 offset2;
  u32 result;
  u32 state3;
  GenObj_sg2_chunk4_00084d58_ptr3 *entry3;
  s32 offset3;
  GenObj_sg2_chunk4_00084d58_ptr4 *entry4;
  u32 word;
  s32 *handle;
  GT_STORE_P(frame.f_4c , (void *) object2);
  state = GT_LOAD_FN(GenVfn_00084d58_4, GT_LOAD_P(GenVt_00084d58_object, object->f_0)->f_2c)(object, object2, object3, gt_u32_from_ptr(object4), gt_ptr_from_u32(value5), fvalue6);
  if (0 < state)
  {
    state2 = GT_LOAD_FN(GenVfn_00084d58_6, GT_LOAD_P(GenVt_00084d58_object4, object4->f_0)->f_64)(object4, 0, 0, 0);
    if ((state2 < 0) || (state <= state2))
    {
      frame.f_50 = 4;
    }
    else
    {
      state3 = 0;
      entry2 = (void *)(__INTPTR_TYPE__) GT_LOAD_FN(GenVfn_00084d58_8, GT_LOAD_P(GenVt_00084d58_object3, object3->f_0)->f_1c)(object3, state2);
      if (((u32)(__INTPTR_TYPE__) entry2) != 0)
      {
        GT_LOAD_FN(GenVfn_00084d58_1, GT_LOAD_P(GenVt_00084d58_ptr2, entry2->f_0)->f_50)(entry2, frame.f_70);
        state3 = ((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0])) & 0xff;
      }
      frame.f_50 = GT_LOAD_FN(GenVfn_00084d58_7, GT_LOAD_P(GenVt_00084d58_object4, object4->f_0)->f_60)(object4);
      if ((state3 != 0) && (frame.f_50 == 1))
      {
        frame.f_50 = 0;
      }
    }
    offset = (s32) ((u8 *) __builtin_alloca(((state * 0x14) + 0x22U) & 0xfffffff0) - (u8 *) frame.f_70);
    entry4 = (GenObj_sg2_chunk4_00084d58_ptr4 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_70) + offset);
    entry3 = (GenObj_sg2_chunk4_00084d58_ptr3 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_70) + offset);
    offset3 = 0;
    do
    {
      GT_LOAD_FN(GenVfn_00084d58_5, GT_LOAD_P(GenVt_00084d58_object, object->f_0)->f_30)(frame.f_70, object, offset3);
      if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0])) == 0)
      {
        entry2 = 0;
        result = 0;
        word = 0;
        handle = 0;
      }
      else
      {
        GT_LOAD_FN(GenVfn_00084d58_1, GT_LOAD_P(GenVt_00084d58_obj1, ((GenObj_sg2_chunk4_00084d58_obj1 *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0]))->f_0)->f_2c)(GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0]), (GenObj_sg2_chunk4_00084d58_obj2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_70) + 8));
        entry2 = GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[2]);
        result = frame.f_5c;
        word = frame.f_60;
        handle = (void *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[3]);
      }
      entry = (void *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]);
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      GT_STORE_P(entry3->f_4 , handle);
      entry3->f_8 = word;
      entry3->f_c = result;
      if ((((u32)(__INTPTR_TYPE__) entry) != 0) && ((offset2 = entry->f_4, entry->f_4 = offset2 + (-1), offset2 == 1)))
      {
        GT_LOAD_FN(GenVfn_00084d58_3, GT_LOAD_P(GenVt_00084d58_ptr, entry->f_0)->f_8)(entry);
        offset2 = entry->f_8;
        entry->f_8 = offset2 + (-1);
        if (offset2 == 1)
        {
          GT_LOAD_FN(GenVfn_00084d58_3, GT_LOAD_P(GenVt_00084d58_ptr, entry->f_0)->f_c)(entry);
        }
      }
      offset3 = offset3 + 1;
      entry3 = ((void *) entry3) + 0x14;
    }
    while (state != offset3);
    offset3 = 0;
    gen_callee_b0db4d_0010c1f0(GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_00084d58_1, frame.f_4c)->f_0, ((s32)(__INTPTR_TYPE__) frame.f_70) + offset, state);
    do
    {
      GT_LOAD_FN(GenVfn_00084d58_5, GT_LOAD_P(GenVt_00084d58_object, object->f_0)->f_30)(frame.f_70, object, offset3);
      if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0])) != 0) && ((offset = GT_LOAD_FN(GenVfn_00084d58_8, GT_LOAD_P(GenVt_00084d58_object3, object3->f_0)->f_1c)(object3, offset3), offset != 0)))
      {
        entry2 = (void *) GT_LOAD_FN(GenVfn_00084d58_9, GT_LOAD_P(GenVt_00084d58_object3, object3->f_0)->f_18)(object3, offset3);
        offset2 = GT_LOAD_FN(GenVfn_00084d58_6, GT_LOAD_P(GenVt_00084d58_ptr2, entry2->f_0)->f_c)(entry2, 0, 0, 0);
        result = 0;
        if (offset2 != 0)
        {
          offset2 = GT_LOAD_FN(GenVfn_00084d58_6, GT_LOAD_P(GenVt_00084d58_ptr2, entry2->f_0)->f_10)(entry2, 0, 0, 0);
          result = 1;
          if (offset2 == 0)
          {
            result = 0;
          }
        }
        GT_LOAD_FN(GenVfn_00084d58_2, GT_LOAD_P(GenVt_00084d58_obj1, ((GenObj_sg2_chunk4_00084d58_obj1 *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0]))->f_0)->f_18)(GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[0]), GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_00084d58_1, frame.f_4c), offset, result, offset3 == state2, (s32) ((s8) entry4->f_11), frame.f_50);
      }
      entry2 = GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]);
      if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1])) != 0) && ((offset = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]))[1] = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_00084d58_3, GT_LOAD_P(GenVt_00084d58_obj2, ((GenObj_sg2_chunk4_00084d58_obj2 *) GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk4_00084d58_ptr2, frame.f_70[1]));
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_00084d58_6, GT_LOAD_P(GenVt_00084d58_ptr2, entry2->f_0)->f_c)(entry2, 0, 0, 0);
        }
      }
      offset3 = offset3 + 1;
      entry4 = ((void *) entry4) + 0x14;
    }
    while (state != offset3);
  }
  return;
}
