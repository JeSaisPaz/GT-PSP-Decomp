/* GT PSP EBOOT 0x0001bef4 - leaf helper */
#include "gen_sg2_b1.h"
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

void fn_str_mdomnode_0001bef4(u32 value, s32 value2, GenObj_sg2_b1_arg2_a00614 *object3)
{
  GenFrame_0001bef4 frame;
  s32 state;
  s32 offset;
  s32 state2;
  GenObj_sg2_b1_0001bef4_ptr *entry;
  u32 *handle;
  GenObj_sg2_b1_0001bef4_obj1 *entry2;
  GenObj_sg2_b1_0001bef4_ptr4 *entry3;
  s32 *handle2;
  u64 result;
  GenVt_0001bef4_ptr3 *entry4;
  GenVt_0001bef4_tmp3 *entry5;
  (void) value;
  if (4 < value2)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, object3->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495294);
      state = 0;
    }
    entry4 = GT_LOAD_P(void, ((GT_PTR32(void) *) entry2)[0]);
    GT_LOAD_FN(GenVfn_0001bef4_1, entry4->f_c)(&frame.f_e8, entry2);
    gen_callee_5c9747_00384f44(&frame.f_ec, &frame.f_e8);
    gen_callee_ae0f80_0030c204(frame.f_70, GT_LOAD_P(u8, frame.f_ec), 1);
    entry2 = (void *) (&frame.f_b8);
    handle2 = frame.f_70;
    do
    {
      entry3 = (void *) handle2;
      entry = (void *) entry2;
      state = entry3->f_4;
      offset = entry3->f_8;
      state2 = entry3->f_c;
      entry->f_0 = entry3->f_0;
      handle2 = ((void *) entry3) + 0x10;
      entry->f_4 = state;
      entry->f_8 = offset;
      entry->f_c = state2;
      entry2 = (void *) (&entry->f_10);
    }
    while (handle2 != ((s32 *) (((u8 *) frame.f_70) + 48)));
    state = (s32) (__UINTPTR_TYPE__) *handle2;
    offset = entry3->f_14;
    entry->f_18 = entry3->f_18;
    entry->f_10 = state;
    entry->f_14 = offset;
    if (((u32) frame.f_b8) == 0)
    {
      gen_callee_8f3c2f_0022ea94(&frame.f_c8);
      entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8);
      state = frame.f_b0[6];
      if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_arru8_0049531c);
        state = frame.f_b0[6];
      }
      gen_callee_2b702e_0022e350(entry2, state, frame.f_b0[2], 1);
      gen_callee_e6329f_00331254(state);
      entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8);
      if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_arru8_0049531c);
      }
      gen_callee_0ea806_00272abc(&frame.f_e4, ((void *) entry2) + 0x14);
      gen_callee_3403e7_002579ec(&frame.f_c8);
    }
    else
    {
      gen_callee_b71f33_0023cc14(&frame.f_e4, gen_arrs32_004f2ed8);
    }
    if (((GT_LOAD_P(u8, frame.f_ec) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_ec) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_ec) + (-0xc), frame.f_fe);
    }
    gen_callee_0ea806_00272abc(frame.f_e0, ((void *) object3) + 4);
    if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_e4) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495324);
      state = 0;
    }
    entry4 = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_e4))[0]);
    GT_LOAD_FN(GenVfn_0001bef4_2, entry4->f_70)(frame.f_f0, GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_e4), frame.f_e0);
    gen_callee_d1e6ed_0023ccf8(&frame.f_dc, frame.f_f0);
    gen_callee_3403e7_002579ec(frame.f_f0);
    state = frame.f_dc;
    if (frame.f_dc == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495330);
    }
    gen_callee_4abda2_0023d258(&frame.f_d8, state, 0);
    gen_callee_0ea806_00272abc(frame.f_d4, ((void *) object3) + 8);
    entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_d8);
    if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_d8) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495324);
      state = 0;
    }
    entry4 = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_d8))[0]);
    GT_LOAD_FN(GenVfn_0001bef4_2, entry4->f_70)(frame.f_f8, entry2, frame.f_d4);
    gen_callee_d1e6ed_0023ccf8(&frame.f_f4, frame.f_f8);
    gen_callee_10fe37_00257ad8(&frame.f_dc, frame.f_f4);
    gen_callee_3403e7_002579ec(&frame.f_f4);
    gen_callee_3403e7_002579ec(frame.f_f8);
    state = frame.f_dc;
    if (frame.f_dc == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495330);
    }
    state = gen_callee_e31161_0023cbf8(state);
    gen_callee_5fe23a_0001baf8(state);
    gen_callee_0ea806_00272abc(frame.f_d0, ((void *) object3) + 0xc);
    gen_callee_0ea806_00272abc(frame.f_cc, (GenObj_sg2_b1_arg2_a00614 *) (((u8 *) object3) + 16));
    if (0 < state)
    {
      offset = 0;
      do
      {
        state2 = frame.f_dc;
        if (frame.f_dc == 0)
        {
          gen_callee_14d76a_00257b7c(gen_str_00495330, 0);
        }
        gen_callee_4abda2_0023d258(&frame.f_fc, state2, offset);
        gen_callee_a4acde_00257ad8(&frame.f_d8, frame.f_fc);
        gen_callee_3403e7_002579ec(&frame.f_fc);
        entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_d8);
        if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_d8) == 0)
        {
          gen_callee_14d76a_00257b7c(gen_str_00495324, 0);
        }
        gen_callee_cf708c_0023d9e0(&frame.f_c8, entry2);
        entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8);
        if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_00495340);
        }
        entry5 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8)))[0]);
        GT_LOAD_FN(GenVfn_0001bef4_2, entry5->f_9c)(&frame.f_c4, entry2, frame.f_d0);
        entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c4);
        if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c4) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00495294);
        }
        entry5 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c4)))[0]);
        GT_LOAD_FN(GenVfn_0001bef4_1, entry5->f_c)(&frame.f_c0, entry2);
        result = gen_callee_17a2ee_0012c170(GT_LOAD_P(u8, frame.f_c0));
        entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8);
        if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_c8) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_arru8_00495340);
        }
        GT_LOAD_FN(GenVfn_0001bef4_2, GT_LOAD_P(GenVt_0001bef4_ptr3, entry2->f_0)->f_9c)(&frame.f_bc, entry2, frame.f_cc);
        entry2 = GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_bc);
        if (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_bc) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00495294);
        }
        entry5 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0001bef4_obj1, frame.f_bc)))[0]);
        frame.f_b0[0] = gt_fpu_bits(GT_LOAD_FN(GenVfn_0001bef4_3, entry5->f_54)(entry2));
        frame.f_b0[1] = offset;
        frame.f_b8 = result;
        gen_callee_9174a4_0001bb28(offset, &frame.f_b8);
        gen_callee_3403e7_002579ec(&frame.f_bc);
        handle = (void *) (GT_LOAD_P(u8, frame.f_c0) + (-0xc));
        if (handle != gen_arru32_00570fd0)
        {
          state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_c0) + (-4), 0xffffffff);
          if (state2 < 1)
          {
            gen_callee_dfb6e0_0038142c(handle, &frame.f_ff);
          }
        }
        gen_callee_3403e7_002579ec(&frame.f_c4);
        offset = offset + 1;
        gen_callee_3403e7_002579ec(&frame.f_c8);
      }
      while (state != offset);
    }
    gen_callee_3403e7_002579ec(frame.f_cc);
    gen_callee_3403e7_002579ec(frame.f_d0);
    gen_callee_3403e7_002579ec(frame.f_d4);
    gen_callee_3403e7_002579ec(&frame.f_d8);
    gen_callee_5725f3_002579ec(&frame.f_dc);
    gen_callee_3403e7_002579ec(frame.f_e0);
    gen_callee_3403e7_002579ec(&frame.f_e4);
    if ((GT_LOAD_P(u8, frame.f_e8) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_e8) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_e8) + (-0xc), &frame.f_100);
      }
    }
  }
  return;
}
