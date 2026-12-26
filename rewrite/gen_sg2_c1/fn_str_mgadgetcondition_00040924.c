/* GT PSP EBOOT 0x00040924 - leaf helper */
#include "gen_sg2_c1.h"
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

void fn_str_mgadgetcondition_00040924(u32 value, u32 value2, s32 value3, GenObj_sg2_c1_arg3_efad50 *object4)
{
  GenFrame_00040924 frame;
  u8 result;
  void *handle;
  s32 offset;
  GenObj_sg2_c1_00040924_ptr *entry;
  s32 state;
  u32 result2;
  (void) value;
  (void) value2;
  if (2 < value3)
  {
    gen_callee_6aa3e5_000407e8(gt_u32_from_ptr(&frame.f_60), value2);
    if (frame.f_60 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    handle = gen_callee_45fb71_00040634(frame.f_60);
    gen_callee_5725f3_002579ec(&frame.f_60);
    entry = GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, object4->f_4);
    frame.f_54 = 0;
    frame.f_50 = 0;
    frame.f_4c = 0;
    frame.f_48 = 0;
    frame.f_44[0] = 0;
    frame.f_44[1] = 0;
    frame.f_44[2] = 0;
    frame.f_44[3] = 0;
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
    }
    result = GT_LOAD_FN(GenVfn_00040924_1, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_3c)(entry);
    frame.f_48 = (((u32) (((u32) ((((u32) frame.f_48) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) result) & 255);
    gen_callee_297b82_00294674(&frame.f_5c, ((void *) object4) + 8);
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00040924_4, GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, frame.f_5c)->f_14)->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      offset = 0;
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00040924_ptr, entry->f_0);
    }
    frame.f_54 = gt_fpu_bits(GT_LOAD_FN(GenVfn_00040924_1_f, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_54)(entry));
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00040924_4, GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, frame.f_5c)->f_14)->f_4_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      offset = 0;
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00040924_ptr, entry->f_0);
    }
    frame.f_50 = gt_fpu_bits(GT_LOAD_FN(GenVfn_00040924_1_f, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_54)(entry));
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00040924_4, GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, frame.f_5c)->f_14)->f_8);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      offset = 0;
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00040924_ptr, entry->f_0);
    }
    frame.f_4c = gt_fpu_bits(GT_LOAD_FN(GenVfn_00040924_1_f, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_54)(entry));
    gen_callee_297b82_00294674(&frame.f_58, ((void *) object4) + 0xc);
    offset = 0;
    do
    {
      entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) (offset + GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, frame.f_58)->f_14_s32))));
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498908);
      }
      result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_00040924_1_f, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_54)(entry));
      state = offset + 4;
      *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_44) + offset)) = result2;
      offset = state;
    }
    while (state != 0x10);
    entry = GT_LOAD_P(GenObj_sg2_c1_00040924_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      offset = 0;
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00040924_ptr, entry->f_0);
    }
    result2 = GT_LOAD_FN(GenVfn_00040924_1, GT_LOAD_P(GenVt_00040924_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_e2b349_0008fd4c(handle, result2, &frame.f_54);
    gen_callee_3403e7_002579ec(&frame.f_58);
    gen_callee_3403e7_002579ec(&frame.f_5c);
  }
  return;
}
