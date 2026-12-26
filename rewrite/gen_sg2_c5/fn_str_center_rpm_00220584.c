/* GT PSP EBOOT 0x00220584 - leaf helper */
#include "gen_sg2_c5.h"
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

void fn_str_center_rpm_00220584(s32 *object, GenObj_sg2_c5_arg1_9f68a2 *value2)
{
  GenFrame_00220584 frame;
  u8 *handle;
  s32 *handle2;
  GenObj_sg2_c5_00220584_tmp *entry;
  void *handle3;
  void *cursor;
  GenFp_00220584_ptr3 word;
  u8 *handle4;
  GenObj_sg2_c5_00220584_ptr5 *entry2;
  void *handle5;
  GenVt_00220584_tmp *entry3;
  frame.f_40 = 0;
  GT_STORE_P(frame.f_3c , (void *) object);
  do
  {
    gen_callee_bfce32_00294a70(&frame.f_48);
    handle = GT_LOAD_P(void, gen_ptr_004b206c);
    if (0 < value2->f_c)
    {
      handle5 = 0;
      entry = GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, value2->f_10);
      while (1)
      {
        entry2 = (void *) (((void *) entry) + (((s32)(__INTPTR_TYPE__) handle5) * 0x10));
        gen_callee_7bbc93_0027d3f4(&frame.f_44);
        handle2 = (void *) GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44);
        if (GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a6e44);
          entry = 0;
        }
        else
        {
          entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44)->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00220584_ptr3, entry3->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_50, gen_str_004a6e4c, frame.f_87);
        gen_callee_90caa8_002692d4(frame.f_4c, &frame.f_50);
        gen_callee_be5e01_00281b1c(frame.f_54, (s32) entry2->f_0);
        (*word)(handle2, frame.f_4c, frame.f_54);
        gen_callee_3403e7_002579ec(frame.f_54);
        gen_callee_3403e7_002579ec(frame.f_4c);
        handle4 = (void *) (((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_50) + (-0xc))));
        if ((handle != handle4) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_50) + (-4))), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_8c);
        }
        handle2 = (void *) GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44);
        if (GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a6e44);
          entry = 0;
        }
        else
        {
          entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44)->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00220584_ptr3, entry3->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_5c, gen_str_004a6e58, &frame.f_88);
        gen_callee_90caa8_002692d4(frame.f_58, &frame.f_5c);
        gen_callee_be5e01_00281b1c(frame.f_60, (s32) entry2->f_2);
        (*word)(handle2, frame.f_58, frame.f_60);
        gen_callee_3403e7_002579ec(frame.f_60);
        gen_callee_3403e7_002579ec(frame.f_58);
        handle4 = (void *) (((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_5c) + (-0xc))));
        if ((handle != handle4) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_5c) + (-4))), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_8d);
        }
        handle2 = (void *) GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44);
        if (GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a6e44);
          entry = 0;
        }
        else
        {
          entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44)->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00220584_ptr3, entry3->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_68, gen_str_004a6e60, &frame.f_89);
        gen_callee_90caa8_002692d4(frame.f_64, &frame.f_68);
        gen_callee_be5e01_00281b1c(frame.f_6c, (s32) entry2->f_4);
        (*word)(handle2, frame.f_64, frame.f_6c);
        gen_callee_3403e7_002579ec(frame.f_6c);
        gen_callee_3403e7_002579ec(frame.f_64);
        handle4 = (void *) (((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_68) + (-0xc))));
        if ((handle != handle4) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_68) + (-4))), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_8e);
        }
        handle2 = (void *) GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44);
        if (GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a6e44);
          entry = 0;
        }
        else
        {
          entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44)->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00220584_ptr3, entry3->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_74, gen_str_004a6e68, &frame.f_8a);
        gen_callee_90caa8_002692d4(frame.f_70, &frame.f_74);
        gen_callee_be5e01_00281b1c(frame.f_78, (s32) entry2->f_6);
        (*word)(handle2, frame.f_70, frame.f_78);
        gen_callee_3403e7_002579ec(frame.f_78);
        gen_callee_3403e7_002579ec(frame.f_70);
        handle4 = (void *) (((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_74) + (-0xc))));
        if ((handle != handle4) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_74) + (-4))), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_8f);
        }
        handle2 = (void *) GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44);
        if (GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_004a6e44);
          entry = 0;
        }
        else
        {
          entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_44)->f_0_ptr1);
        }
        word = GT_LOAD_FN(GenFp_00220584_ptr3, entry3->f_a0);
        gen_callee_fedb89_00381eb8(&frame.f_80, gen_str_004a6e70, &frame.f_8b);
        gen_callee_90caa8_002692d4(frame.f_7c, &frame.f_80);
        gen_callee_be5e01_00281b1c(frame.f_84, entry2->f_8);
        (*word)(handle2, frame.f_7c, frame.f_84);
        gen_callee_3403e7_002579ec(frame.f_84);
        gen_callee_3403e7_002579ec(frame.f_7c);
        handle4 = (void *) (((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_80) + (-0xc))));
        if ((handle != handle4) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00220584_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, frame.f_80) + (-4))), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle4, &frame.f_90);
        }
        entry = GT_LOAD_P(void, frame.f_48);
        if (GT_LOAD_P(void, frame.f_48) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a6e80);
        }
        handle3 = GT_LOAD_P(u8, entry->f_18);
        if (handle3 == GT_LOAD_P(void, entry->f_1c))
        {
          gen_callee_b5588e_0038603c(((void *) entry) + 0x14, GT_LOAD_P(u8, entry->f_18), &frame.f_44);
        }
        else
        {
          cursor = 0;
          if (handle3 != 0)
          {
            gen_callee_fdebd6_00272abc(handle3, &frame.f_44);
            cursor = GT_LOAD_P(u8, entry->f_18);
          }
          GT_STORE_P(entry->f_18_ptr1 , cursor + 4);
        }
        gen_callee_3403e7_002579ec(&frame.f_44);
        handle5 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle5) + 1);
        if (((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, value2->f_c_ptr)))) <= ((s32) (__INTPTR_TYPE__) (handle5)))
          break;
        entry = GT_LOAD_P(GenObj_sg2_c5_00220584_tmp, value2->f_10);
      }

    }
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00220584_obj1, frame.f_3c)->f_0_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6e80);
    }
    handle5 = GT_LOAD_P(u8, entry->f_18);
    if (handle5 == GT_LOAD_P(void, entry->f_1c))
    {
      gen_callee_b5588e_0038603c(((void *) entry) + 0x14, GT_LOAD_P(u8, entry->f_18), &frame.f_48);
    }
    else
    {
      handle3 = 0;
      if (handle5 != 0)
      {
        gen_callee_7e75f5_fix944b37_00272abc(handle5, &frame.f_48);
        handle3 = GT_LOAD_P(u8, entry->f_18);
      }
      GT_STORE_P(entry->f_18_ptr1 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 4));
    }
    gen_callee_5725f3_fixde78b1_002579ec(&frame.f_48);
    value2 = ((void *) value2) + 8;
    frame.f_40 = frame.f_40 + 1;
  }
  while (frame.f_40 != 2);
  return;
}
