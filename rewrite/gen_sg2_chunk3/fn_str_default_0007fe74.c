/* GT PSP EBOOT 0x0007fe74 - leaf helper */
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

u32 fn_str_default_0007fe74(GenObj_sg2_chunk3_arg0_f365dd *value, u32 value2, s8 *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_0007fe74 frame;
  void *handle;
  GenObj_sg2_chunk3_0007fe74_ptr *entry;
  s32 state;
  void *handle2;
  void *handle3;
  GenObj_sg2_chunk3_0007fe74_ptr2 *entry2;
  GenFp_0007fe74_ptr3 word;
  u32 result;
  if (value->f_16f4 == 0)
  {
    gen_callee_aa5a2e_00378830(frame.f_40, object3, 8);
    frame.f_38 = 0;
    handle = gen_callee_85c97b_003778c4(frame.f_40, gen_str_0049c634);
    result = 0;
    if (((u32)(__INTPTR_TYPE__) handle) == 0)
    {
      gen_callee_874113_00377b6c(frame.f_40, (s8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object3) + 8));
      result = gen_callee_5eb279_00373bfc(frame.f_40);
      object3 = gen_callee_b317bd_00068638(value2, result);
    }
    if (((u32)(__INTPTR_TYPE__) object3) == 0)
    {
      return 0;
    }
    if ((*object3) == '\0')
    {
      return 0;
    }
    entry = gen_callee_e3bb4c_00067080(value2);
    handle = (void *) GT_LOAD_FN(GenVfn_0007fe74_2, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_18)(entry, object3);
    if ((-1) < ((s32)(__INTPTR_TYPE__) handle))
    {
      state = GT_LOAD_FN(GenVfn_0007fe74_3, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_28)(entry, handle);
      if (state == 0)
      {
        GT_LOAD_FN(GenVfn_0007fe74_4, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_24)(entry, handle);
        return 0;
      }
      GT_STORE_P(value->f_16f0_ptr2 , (void *) handle);
      GT_LOAD_FN(GenVfn_0007fe74_5, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_2c)(entry, handle, 0);
      handle2 = (void *) GT_LOAD_FN(GenVfn_0007fe74_6, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_20)(entry, value->f_16f0, 0);
      handle3 = (void *) GT_LOAD_FN(GenVfn_0007fe74_6, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_20)(entry, value->f_16f0, 1);
      handle = gen_callee_0c0786_0035e344(0x48);
      gen_callee_8880f5_0009b1dc(handle, state, handle2, handle3, value4, 1);
      GT_STORE_P(frame.f_4c , gen_callee_0c0786_0035e344(0x10));
      GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_4c)->f_0_u32 = (s32)(__INTPTR_TYPE__) gen_tbl_004bb458;
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_4c))[1] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk3_0007fe74_ptr2 *) 1);
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_4c))[3] = (u32)(__INTPTR_TYPE__) ((void *) handle);
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_4c))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk3_0007fe74_ptr2 *) 1);
      gen_callee_aceece_0038a380(&frame.f_4c, handle, handle);
      entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, value->f_50);
      GT_STORE_P(value->f_50_ptr1 , GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_4c));
      GT_STORE_P(value->f_4c_ptr1 , handle);
      GT_STORE_P(frame.f_4c , entry2);
      if (((u32)(__INTPTR_TYPE__) entry2) != 0)
      {
        handle = GT_LOAD_P(u8, entry2->f_4);
        GT_STORE_P(entry2->f_4_ptr1 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-1)));
        if (handle == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0007fe74_1, GT_LOAD_P(GenVt_0007fe74_ptr2, entry2->f_0)->f_8)(entry2);
          handle = GT_LOAD_P(u8, entry2->f_8);
          GT_STORE_P(entry2->f_8_ptr1 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-1)));
          if (handle == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_0007fe74_1, GT_LOAD_P(GenVt_0007fe74_ptr2, entry2->f_0)->f_c)(entry2);
            handle = GT_LOAD_P(void, value->f_4c);
          }
          else
          {
            handle = GT_LOAD_P(void, value->f_4c);
          }
        }
        else
        {
          handle = GT_LOAD_P(void, value->f_4c);
        }
      }
      frame.f_48 = 0;
      GT_STORE_P(frame.f_44 , 0);
      gen_callee_6cf800_0009a258(handle, &frame.f_48);
      entry2 = GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44);
      if ((((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44)) != 0) && ((handle = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-1))), handle == ((void *) 1))))
      {
        GT_LOAD_FN(GenVfn_0007fe74_1, GT_LOAD_P(GenVt_0007fe74_obj1, ((GenObj_sg2_chunk3_0007fe74_obj1 *) GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_0007fe74_ptr2, frame.f_44));
        handle = GT_LOAD_P(u8, entry2->f_8);
        GT_STORE_P(entry2->f_8_ptr1 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-1)));
        if (handle == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0007fe74_1, GT_LOAD_P(GenVt_0007fe74_ptr2, entry2->f_0)->f_c)(entry2);
        }
      }
      value->f_16f4_u32 = 1;
      handle2 = (void *) GT_LOAD_P(void, value->f_16f0_ptr1);
      word = GT_LOAD_FN(GenFp_0007fe74_ptr3, GT_LOAD_P(GenVt_0007fe74_ptr, entry->f_0)->f_30);
      result = gen_callee_26509f_0006831c(gt_ptr_from_u32(value2), result);
      (*word)(entry, handle2, result);
      if (value->f_16f4 == 0)
      {
        return 0;
      }
      gen_callee_765dd5_00067c14(value2);
      value->f_16ec = value->f_16ec | 4;
      return value->f_16f4_u32;
    }
  }
  return 0;
}
