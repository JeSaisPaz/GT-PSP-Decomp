/* GT PSP EBOOT 0x00047478 - leaf helper */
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

u32 fn_str_mraceparameter_00047478(s32 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00047478 frame;
  void *handle;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  void *handle2;
  s32 word;
  GenObj_sg2_c1_00047478_ptr *entry;
  u32 *handle3;
  u8 *handle4;
  if (value3 < 1)
  {
    gen_callee_68c628_00043008(&frame.f_48, gt_ptr_from_u32(value2));
    if (frame.f_48 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    handle = gen_callee_e5e140_00042e50(frame.f_48);
    gen_callee_5725f3_002579ec(&frame.f_48);
    result = gen_callee_af9faf_000d0e4c(handle, 0);
    result2 = gen_callee_363505_000d0ec8(handle, 0);
    result3 = gen_callee_8832cb_000d0f2c(handle, 0);
    result4 = gen_callee_af9faf_000d0e4c(handle, 1);
    result5 = gen_callee_363505_000d0ec8(handle, 1);
    handle = gen_callee_0c9d19_000d0f2c(handle, 1);
    gen_callee_0f94bd_00294c1c(frame.f_40, 6);
    handle3 = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14);
    gen_callee_be5e01_00281b1c(&frame.f_4c, result);
    if (handle3 != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)) + 16);
    gen_callee_be5e01_00281b1c(&frame.f_50, result2);
    if (handle3 != (&frame.f_50))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_50);
    }
    gen_callee_3403e7_002579ec(&frame.f_50);
    handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)) + 8);
    gen_callee_be5e01_00281b1c(&frame.f_54, result3);
    if (handle3 != (&frame.f_54))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_54);
    }
    gen_callee_3403e7_002579ec(&frame.f_54);
    handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)) + 12);
    gen_callee_be5e01_00281b1c(&frame.f_58, result4);
    if (handle3 != (&frame.f_58))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_58);
    }
    gen_callee_3403e7_002579ec(&frame.f_58);
    handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)) + 16);
    gen_callee_be5e01_00281b1c(&frame.f_5c, result5);
    if (handle3 != (&frame.f_5c))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_5c);
    }
    gen_callee_3403e7_002579ec(&frame.f_5c);
    handle4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)) + 20);
    gen_callee_6e05c0_00281b1c(&frame.f_60, handle);
    if (((void *) handle4) != (&frame.f_60))
    {
      gen_callee_a4acde_00257ad8(handle4, frame.f_60);
    }
    gen_callee_3403e7_002579ec(&frame.f_60);
    if (((void *) object) != frame.f_40)
    {
      gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0]));
    }
    return gen_callee_3403e7_002579ec(frame.f_40);
  }
  else
  {
    gen_callee_4b1528_00294674(frame.f_40, value4);
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00047478_2, GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])->f_14)->f_0_ptr);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    handle = (void *)(__INTPTR_TYPE__) GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])) + 20))) + 4))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])) + 20))) + 8))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result2 = GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])) + 20))) + 0xc))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result3 = GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((*((s32 *) ((GenObj_sg2_c1_GenObjNest_00047478_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])) + 20)))) + 0x10))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result4 = GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((*((s32 *) ((GenObj_sg2_c1_GenObjNest_00047478_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00047478_ptr, frame.f_40[0])) + 20)))) + 0x14))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result5 = GT_LOAD_FN(GenVfn_00047478_1, GT_LOAD_P(GenVt_00047478_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_0a67fe_00043008(&frame.f_44, value2);
    if (frame.f_44 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    handle2 = gen_callee_e5e140_00042e50(frame.f_44);
    gen_callee_5725f3_002579ec(&frame.f_44);
    gen_callee_b8a525_000d0e68(handle2, 0, handle);
    gen_callee_2051a6_000d0ee4(handle2, 0, result);
    gen_callee_1f35f8_000d0f48(handle2, 0, result2);
    gen_callee_e09743_000d0e68(handle2, 1, result3);
    gen_callee_2051a6_000d0ee4(handle2, 1, result4);
    gen_callee_1f35f8_000d0f48(handle2, 1, result5);
    return gen_callee_3403e7_002579ec(frame.f_40);
  }
}
