/* GT PSP EBOOT 0x00237e8c - leaf helper */
#include "gen_sg2_c6.h"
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

void gen_sg2_c6_00237e8c(s32 *object, u32 value2, s32 value3, GenObj_sg2_c6_arg3_3da9f3 *object4)
{
  GenFrame_00237e8c frame;
  s32 state;
  u8 *handle;
  GenVt_00237e8c_tmp2 *entry;
  s32 state2;
  GT_PTR32(s32) *handle2;
  u8 *handle3;
  GenObj_sg2_c6_00237e8c_ptr4 *entry2;
  GenFp_00237e8c_ptr5 word;
  u32 *handle4;
  s32 offset;
  void *handle5;
  if (0 < value3)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, object4->f_0);
    GT_STORE_P(frame.f_40 , object);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
      state2 = 0;
    }
    else
    {
      (void) state2;
    }
    GT_LOAD_FN(GenVfn_00237e8c_1, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_c)(&frame.f_58, entry2);
    state2 = (s32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_58);
    gen_callee_f3d7f4_002369d0(&frame.f_5c, value2);
    if (GT_LOAD_P(GenObj_sg2_c6_GenObjNest_00237e8c_1, frame.f_5c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
      handle5 = 0;
    }
    else
    {
      handle5 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c6_GenObjNest_00237e8c_1, frame.f_5c)->f_14_ptr);
    }
    gen_callee_3403e7_002579ec(&frame.f_5c);
    state = gen_callee_3fb248_002b8aa4(handle5, state2);
    gen_callee_0f94bd_00294c1c(&frame.f_54, state);
    if (0 < state)
    {
      offset = 0;
      do
      {
        gen_callee_7bbc93_0027d3f4(frame.f_50);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
          entry = 0;
        }
        else
        {
          entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0])->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, entry->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_64, gen_str_004a967c, frame.f_ba);
        gen_callee_90caa8_002692d4(frame.f_60, &frame.f_64);
        gen_callee_be5e01_00281b1c(frame.f_68, offset);
        (*word)(entry2, frame.f_60, frame.f_68);
        gen_callee_3403e7_002579ec(frame.f_68);
        gen_callee_3403e7_002579ec(frame.f_60);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_64) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_64) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_c5);
        }
        handle = gen_callee_a3d386_002b8b0c(handle5, state2, offset);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_70, gen_arru8_004a9684, &frame.f_bb);
        gen_callee_90caa8_002692d4(frame.f_6c, &frame.f_70);
        handle3 = gen_arru8_0048a7cc;
        if (handle != 0)
        {
          handle3 = handle;
        }
        gen_callee_fedb89_00381eb8(&frame.f_78, handle3, &frame.f_bc);
        gen_callee_90caa8_002692d4(frame.f_74, &frame.f_78);
        (*word)(entry2, frame.f_6c, frame.f_74);
        gen_callee_3403e7_002579ec(frame.f_74);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_78) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_78) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_c6);
        }
        gen_callee_3403e7_002579ec(frame.f_6c);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_70) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_70) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_c7);
        }
        handle = gen_callee_755a82_002b8b44(handle5, state2, offset);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_80, gen_arru8_004a968c, &frame.f_bd);
        gen_callee_90caa8_002692d4(frame.f_7c, &frame.f_80);
        handle3 = gen_arru8_0048a7cc;
        if (handle != 0)
        {
          handle3 = handle;
        }
        gen_callee_fedb89_00381eb8(&frame.f_88, handle3, &frame.f_be);
        gen_callee_90caa8_002692d4(frame.f_84, &frame.f_88);
        (*word)(entry2, frame.f_7c, frame.f_84);
        gen_callee_3403e7_002579ec(frame.f_84);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_88) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_88) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_c8);
        }
        gen_callee_3403e7_002579ec(frame.f_7c);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_80) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_80) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_c9);
        }
        handle = gen_callee_4a80e2_002b88f4(handle5, state2, offset);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_90, gen_str_004a9694, &frame.f_bf);
        gen_callee_90caa8_002692d4(frame.f_8c, &frame.f_90);
        handle3 = gen_arru8_0048a7cc;
        if (handle != 0)
        {
          handle3 = handle;
        }
        gen_callee_fedb89_00381eb8(&frame.f_98, handle3, &frame.f_c0);
        gen_callee_90caa8_002692d4(frame.f_94, &frame.f_98);
        (*word)(entry2, frame.f_8c, frame.f_94);
        gen_callee_3403e7_002579ec(frame.f_94);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_98) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_98) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_ca);
        }
        gen_callee_3403e7_002579ec(frame.f_8c);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_90) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_90) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_cb);
        }
        handle = gen_callee_fdc1d4_002b8ad4(handle5, state2, offset);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_a0, gen_str_004a969c, &frame.f_c1);
        gen_callee_90caa8_002692d4(frame.f_9c, &frame.f_a0);
        handle3 = gen_arru8_0048a7cc;
        if (handle != 0)
        {
          handle3 = handle;
        }
        gen_callee_fedb89_00381eb8(&frame.f_a8, handle3, &frame.f_c2);
        gen_callee_90caa8_002692d4(frame.f_a4, &frame.f_a8);
        (*word)(entry2, frame.f_9c, frame.f_a4);
        gen_callee_3403e7_002579ec(frame.f_a4);
        handle4 = (void *) (GT_LOAD_P(u8, frame.f_a8) + (-0xc));
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_a8) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_cc);
        }
        gen_callee_3403e7_002579ec(frame.f_9c);
        handle4 = GT_LOAD_P(void, frame.f_a0) + (-0xc);
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_a0) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_cd);
        }
        handle = gen_callee_680a5b_002b8b7c(handle5, state2, offset);
        entry2 = GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]);
        if (GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a9674);
        }
        word = GT_LOAD_FN(GenFp_00237e8c_ptr5, GT_LOAD_P(GenVt_00237e8c_ptr4, entry2->f_0)->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_b0, gen_str_004a96a4, &frame.f_c3);
        gen_callee_90caa8_002692d4(frame.f_ac, &frame.f_b0);
        handle3 = gen_arru8_0048a7cc;
        if (handle != 0)
        {
          handle3 = handle;
        }
        gen_callee_fedb89_00381eb8(&frame.f_b8, handle3, &frame.f_c4);
        gen_callee_90caa8_002692d4(frame.f_b4, &frame.f_b8);
        (*word)(entry2, frame.f_ac, frame.f_b4);
        gen_callee_3403e7_002579ec(frame.f_b4);
        handle4 = GT_LOAD_P(void, frame.f_b8) + (-0xc);
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_b8) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_ce);
        }
        gen_callee_3403e7_002579ec(frame.f_ac);
        handle4 = GT_LOAD_P(void, frame.f_b0) + (-0xc);
        if ((handle4 != gen_arru32_00570fd0) && ((entry = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_b0) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_cf);
        }
        handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c6_GenObjNest_00237e8c_3, frame.f_54)->f_14_ptr) + (offset * 4);
        if (((void *) handle2) != frame.f_50)
        {
          gen_callee_1a9d02_00257ad8(handle2, GT_LOAD_P(GenObj_sg2_c6_00237e8c_ptr4, frame.f_50[0]));
        }
        offset = offset + 1;
        gen_callee_3403e7_002579ec(frame.f_50);
      }
      while (state != offset);
    }
    if (((void *) GT_LOAD_P(s32, frame.f_40)) != (&frame.f_54))
    {
      gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_40), GT_LOAD_P(GenObj_sg2_c6_GenObjNest_00237e8c_3, frame.f_54));
    }
    gen_callee_3403e7_002579ec(&frame.f_54);
    if (((GT_LOAD_P(void, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_a8109e_fixe0e4f2_0035c804(GT_LOAD_P(void, frame.f_58) + (-4), 0xffffffff), state2 < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(void, frame.f_58) + (-0xc), &frame.f_d0);
    }
  }
  return;
}
