/* GT PSP EBOOT 0x000882b8 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_000882b8(GenObj_sg2_c4_arg0_b57c4c *value, void *value2)
{
  GenFrame_000882b8 frame;
  u16 result;
  s32 state;
  GenObj_sg2_c4_000882b8_ptr *entry;
  void *cursor;
  void *handle;
  void *handle2;
  GenObj_sg2_c4_000882b8_tmp5 *entry2;
  s32 state2;
  s32 state3;
  state = gen_callee_4d9882_0008fd14(GT_LOAD_P(void, value->f_10_ptr));
  if (0 < state)
  {
    handle2 = (void *) GT_LOAD_P(void, value->f_10_ptr);
    entry2 = 0;
    while (1)
    {
      entry = gen_callee_9ffb86_0008fd38(handle2, entry2);
      frame.f_d0 = entry->f_0;
      frame.f_cc = entry->f_4;
      frame.f_c8 = entry->f_8;
      handle2 = gen_callee_cbe5b7_0008fb80(value->f_10, (s32) entry->f_c);
      cursor = gen_callee_93b2f9_000d6f90(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4), handle2);
      if ((-1) < ((s32)(__INTPTR_TYPE__) cursor))
      {
        gen_callee_28f2c1_000dc984(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4), cursor, &frame.f_d0, ((void *) entry) + 0x10, 0, 0);
      }
      if (((u32) state) == ((u32)(__INTPTR_TYPE__) (((void *) entry2) + 1)))
        break;
      handle2 = (void *) GT_LOAD_P(void, value->f_10_ptr);
      entry2 = ((void *) entry2) + 1;
    }

  }
  if (value->f_1c == 2)
  {
    gen_callee_62748d_0008e8f4(GT_LOAD_P(s32, value->f_14));
  }
  else
    if (value->f_1c == 1)
  {
    gen_callee_35a50a_0008e084(GT_LOAD_P(s32, value->f_14));
  }
  state2 = gen_callee_06e1fe_000d0db8(value2);
  if (state2 != 0)
  {
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_2, GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4)->f_618)->f_0) = 1;
    gen_callee_4e461f_000d1a04((GenObj_sg2_c4_GenObjNest_000882b8_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4)) + 4), 0);
    gen_callee_395e6a_000d1ab8((GenObj_sg2_c4_GenObjNest_000882b8_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4)) + 4), 1);
  }
  state3 = gen_callee_7de2b6_000d5f80(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4));
  if (GT_LOAD_P(GenObj_sg2_c4_000882b8_tmp5, value->f_34) == 0)
  {
    if (state3 < 1)
      goto label_1;
  }
  else
  {
    GT_LOAD_P(GenObj_sg2_c4_000882b8_tmp5, value->f_34)->f_1c34_u8 = 1;
    entry2 = GT_LOAD_P(GenObj_sg2_c4_000882b8_tmp5, value->f_34);
    result = gen_callee_280018_000d6160(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4));
    entry2->f_1c32 = result;
    if (state3 < 1)
      goto label_1;
    entry2 = 0;
    do
    {
      cursor = gen_callee_bf28dd_000d22fc(value2);
      if (cursor == 0)
      {
        cursor = GT_LOAD_P(GenObj_sg2_c4_000882b8_tmp5, value->f_34);
        result = gen_callee_84a5de_000d61c8(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4), entry2);
        *((u16 *) (((((s32)(__INTPTR_TYPE__) entry2) * 2) + cursor) + 0x1558)) = result;
      }
      else
      {
        *((u16 *) ((GenObj_sg2_c4_GenObjNest_000882b8_3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_GenObjNest_000882b8_3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c4_000882b8_tmp5, value->f_34)) + ((((s32)(__INTPTR_TYPE__) entry2) * 2))))) + 0x1558))) = 0;
      }
      entry2 = ((void *) entry2) + 1;
    }
    while (((u32) state3) != ((u32)(__INTPTR_TYPE__) entry2));
  }
  entry2 = 0;
  do
  {
    cursor = gen_callee_baf16c_000d2358(value2);
    if (cursor == ((void *) 2))
    {
      cursor = gen_callee_bf28dd_000d22fc(value2);
      if (cursor == ((void *) 1))
      {
        cursor = (void *) 1;
        handle = gen_callee_37329e_000d72c8(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4), entry2);
        if (handle == 0)
          goto label_2;
      }
      cursor = (void *) 2;
    }
    label_2:
    handle = gen_callee_1a209e_000d0db8(value2);

    if (handle != 0)
    {
      cursor = (void *) 0xc;
    }
    gen_callee_e514be_fixa49cc0_000cf1b0(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4)->f_620, entry2, cursor);
    handle = ((void *) entry2) + 1;
    gen_callee_bee147_fixfbf422_000cf020(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_000882b8_1, value->f_4)->f_620, entry2, cursor);
    entry2 = handle;
  }
  while (((u32) state3) != ((u32)(__INTPTR_TYPE__) handle));
  label_1:
  gen_callee_30efed_001138d0(value->f_8);

  frame.f_c0[0] = 4;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_c0);
}
