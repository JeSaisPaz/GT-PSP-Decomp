/* GT PSP EBOOT 0x0023e5e4 - leaf helper */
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

GenObj_sg2_c6_arg0_8c0040 *fn_str_mdomnode_0023e5e4(GenObj_sg2_c6_arg0_8c0040 *object, s32 value2, GenObj_sg2_c6_arg0_8c0040 *object3, s32 value4)
{
  GenFrame_0023e5e4 frame;
  u8 word;
  GenObj_sg2_c6_0023e5e4_tmp *entry;
  s32 offset;
  GenObj_sg2_c6_0023e5e4_ptr *entry2;
  u32 *handle;
  u32 offset2;
  u8 *handle2;
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  GT_STORE_P(frame.f_40 , object3);
  frame.f_3c = value4;
  if ((*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, object3->f_0_ptr1)) + (-0xc)))) == 0)
  {
    gen_callee_2e4a6f_0023d6bc(&frame.f_94, gt_ptr_from_u32(value2));
    offset2 = 0;
    while (1)
    {
      entry = (void *) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94);
      if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94)->f_14;
      }
      if (((u32) ((entry->f_18 - offset) >> 2)) <= offset2)
        break;
      entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((offset2 * 4) + GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94)->f_14))));
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      GT_LOAD_FN(GenVfn_0023e5e4_1, GT_LOAD_P(GenVt_0023e5e4_ptr, entry2->f_0)->f_c)(&frame.f_98, entry2);
      gen_callee_698f84_0023d01c(&frame.f_a0, value2, &frame.f_98);
      handle2 = GT_LOAD_P(void, frame.f_a0);
      if (GT_LOAD_P(void, frame.f_a0) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bcc);
      }
      gen_callee_c5dd7d_0023e370(&frame.f_9c, handle2, &frame.f_98, frame.f_3c + 1);
      gen_callee_d318a3_00385054(object, &frame.f_9c);
      handle = (void *) (GT_LOAD_P(u8, frame.f_9c) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_9c) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_d2);
      }
      gen_callee_5725f3_fixde78b1_002579ec(&frame.f_a0);
      handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_98)) + (-0xc));
      if (handle == gen_arru32_00570fd0)
      {
        offset2 = offset2 + 1;
      }
      else
      {
        handle2 = gen_callee_4bdea5_0035c804((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_98)) + (-4)), 0xffffffff);
        if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
        {
          gen_callee_dfb6e0_0038142c(handle, &frame.f_d3);
          offset2 = offset2 + 1;
        }
        else
        {
          offset2 = offset2 + 1;
        }
      }
    }

    gen_callee_3403e7_002579ec(&frame.f_94);
  }
  else
  {
    GT_STORE_P(frame.f_98 , gen_arru8_00570fdc);
    if (0 < value4)
    {
      gen_callee_65709b_00332018(frame.f_8c, 0x20, 0x40);
      *((u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_8c) + frame.f_3c)) = 0;
      gen_callee_fedb89_00381eb8(&frame.f_a4, frame.f_8c, &frame.f_d1);
      gen_callee_4782e4_003815e0(&frame.f_98, &frame.f_a4);
      if (((GT_LOAD_P(u8, frame.f_a4) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_a4) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_a4) + (-0xc), &frame.f_d4);
      }
    }
    gen_callee_d318a3_00385054(object, &frame.f_98);
    gen_callee_6ffbba_003eaed0(&frame.f_a8, gen_arru8_004a9d08, GT_LOAD_P(GenObj_sg2_c6_arg0_8c0040, frame.f_40));
    gen_callee_d318a3_00385054(object, &frame.f_a8);
    if (((GT_LOAD_P(u8, frame.f_a8) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_a8) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_a8) + (-0xc), &frame.f_d5);
    }
    gen_callee_893645_0023d554(&frame.f_94, value2);
    offset2 = 0;
    while (1)
    {
      entry = (void *) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94);
      if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94)->f_14;
      }
      if (((u32) ((entry->f_18 - offset) >> 2)) <= offset2)
        break;
      entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((offset2 * 4) + GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_94)->f_14))));
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      GT_LOAD_FN(GenVfn_0023e5e4_1, GT_LOAD_P(GenVt_0023e5e4_ptr, entry2->f_0)->f_c)(frame.f_8c, entry2);
      gen_callee_6ffbba_003eaed0(&frame.f_b0, gen_arru8_004a9d0c, frame.f_8c);
      gen_callee_5c9747_00384f44(&frame.f_ac, &frame.f_b0);
      gen_callee_f584e4_003ead1c(&frame.f_ac, gen_arru8_004a9d10, 2);
      gen_callee_d318a3_00385054(object, &frame.f_ac);
      handle = (void *) (GT_LOAD_P(u8, frame.f_ac) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_ac) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_d6);
      }
      handle = (void *) (GT_LOAD_P(u8, frame.f_b0) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_b0) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_d7);
      }
      gen_callee_efb945_0023cfb0(&frame.f_b8, value2, frame.f_8c);
      handle2 = GT_LOAD_P(void, frame.f_b8);
      if (GT_LOAD_P(void, frame.f_b8) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
      }
      gen_callee_87e217_00384f44(&frame.f_b4, ((void *) handle2) + 0x44);
      gen_callee_d318a3_00385054(object, &frame.f_b4);
      handle = (void *) (GT_LOAD_P(u8, frame.f_b4) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_b4) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_d8);
      }
      gen_callee_5725f3_fixde78b1_002579ec(&frame.f_b8);
      gen_callee_f584e4_003ead1c(object, gen_arru8_004a9d14, 1);
      handle = (void *) (GT_LOAD_P(u8, frame.f_8c[0]) + (-0xc));
      if (handle == gen_arru32_00570fd0)
      {
        offset2 = offset2 + 1;
      }
      else
      {
        handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_8c[0]) + (-4), 0xffffffff);
        if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
        {
          gen_callee_dfb6e0_0038142c(handle, &frame.f_d9);
          offset2 = offset2 + 1;
        }
        else
        {
          offset2 = offset2 + 1;
        }
      }
    }

    gen_callee_bc75c9_0023d6bc(&frame.f_90, value2);
    gen_callee_9f4c7e_fix35dc54_00384f44(&frame.f_bc, value2 + 0x44);
    entry = (void *) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90);
    if ((*((s32 *) (GT_LOAD_P(void, frame.f_bc) + (-0xc)))) == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90)->f_14;
      }
      word = 0;
      if (((entry->f_18 - offset) >> 2) != 0)
      {
        word = 1;
      }
    }
    else
    {
      word = 1;
    }
    if (((GT_LOAD_P(void, frame.f_bc) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_bc) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(void, frame.f_bc) + (-0xc), &frame.f_da);
    }
    if (word)
    {
      gen_callee_f584e4_003ead1c(object, gen_arru8_004a9d18, 1);
      gen_callee_9f4c7e_fix35dc54_00384f44(&frame.f_c0, value2 + 0x44);
      gen_callee_d318a3_00385054(object, &frame.f_c0);
      if (((GT_LOAD_P(void, frame.f_c0) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_c0) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(void, frame.f_c0) + (-0xc), &frame.f_db);
      }
      entry = (void *) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90);
      if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90)->f_14;
      }
      if (((entry->f_18 - offset) >> 2) != 0)
      {
        gen_callee_f584e4_003ead1c(object, gen_arru8_004a9d1c, 1);
      }
      offset2 = 0;
      while (1)
      {
        entry = (void *) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90);
        if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        }
        if (((u32) ((entry->f_18 - entry->f_14) >> 2)) <= offset2)
          break;
        entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((offset2 * 4) + GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90)->f_14))));
        if (entry2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9b98);
          entry = 0;
        }
        else
        {
          (void) entry;
        }
        GT_LOAD_FN(GenVfn_0023e5e4_1, GT_LOAD_P(GenVt_0023e5e4_ptr, entry2->f_0)->f_c)(frame.f_8c, entry2);
        gen_callee_698f84_0023d01c(&frame.f_c8, value2, frame.f_8c);
        handle2 = GT_LOAD_P(void, frame.f_c8);
        if (GT_LOAD_P(void, frame.f_c8) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9bcc);
        }
        gen_callee_c5dd7d_0023e370(&frame.f_c4, handle2, frame.f_8c, frame.f_3c + 1);
        gen_callee_d318a3_00385054(object, &frame.f_c4);
        handle = GT_LOAD_P(void, frame.f_c4) + (-0xc);
        if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_c4) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
        {
          gen_callee_dfb6e0_0038142c(handle, &frame.f_dc);
        }
        gen_callee_5725f3_fixde78b1_002579ec(&frame.f_c8);
        handle = (void *) (GT_LOAD_P(u8, frame.f_8c[0]) + (-0xc));
        if (handle == gen_arru32_00570fd0)
        {
          offset2 = offset2 + 1;
        }
        else
        {
          handle2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_8c[0]) + (-4), 0xffffffff);
          if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
          {
            gen_callee_dfb6e0_0038142c(handle, &frame.f_dd);
            offset2 = offset2 + 1;
          }
          else
          {
            offset2 = offset2 + 1;
          }
        }
      }

      if (GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bf4);
        handle2 = 0;
      }
      else
      {
        handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90)->f_14_ptr);
      }
      if ((((s32) (((u8 *) (GT_LOAD_P(void, *((GT_PTR32(void) *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c6_0023e5e4_ptr, frame.f_90)) + 0x18))))) - ((u8 *) handle2))) >> 2) != 0)
      {
        gen_callee_d318a3_00385054(object, &frame.f_98);
      }
      gen_callee_6ffbba_003eaed0(&frame.f_d0, gen_arru8_004a9d20, GT_LOAD_P(GenObj_sg2_c6_arg0_8c0040, frame.f_40));
      gen_callee_5728a8_fix6516d4_00384f44(&frame.f_cc, &frame.f_d0);
      gen_callee_2c3978_fix375b33_003ead1c(&frame.f_cc, gen_arru8_004a9d24, 2);
      gen_callee_d318a3_00385054(object, &frame.f_cc);
      if (((GT_LOAD_P(void, frame.f_cc) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_cc) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(void, frame.f_cc) + (-0xc), &frame.f_de);
      }
      if (((GT_LOAD_P(void, frame.f_d0) + (-0xc)) != gen_arru8_00570fd0) && ((handle2 = gen_callee_c4c404_fix0784bf_0035c804(GT_LOAD_P(void, frame.f_d0) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(void, frame.f_d0) + (-0xc), &frame.f_df);
      }
    }
    else
    {
      gen_callee_f584e4_003ead1c(object, gen_arru8_004a9d28, 4);
    }
    gen_callee_3403e7_002579ec(&frame.f_90);
    gen_callee_3403e7_002579ec(&frame.f_94);
    handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_98)) + (-0xc));
    if ((handle != gen_arru32_00570fd0) && ((handle2 = gen_callee_4bdea5_0035c804((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_98)) + (-4)), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle, &frame.f_e0);
    }
  }
  return object;
}
