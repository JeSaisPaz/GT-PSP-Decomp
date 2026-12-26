/* GT PSP EBOOT 0x000ddc04 - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000ddc04_op(GenObj_rem_arg0_b8354f *value, GenObj_rem_arg1_ad257c *object2)
{
  GenFrame_000ddc04 frame;
  u8 word;
  u8 result;
  u8 state;
  GenObj_rem_000ddc04_tmp *entry;
  GenObj_rem_000ddc04_ptr *entry2;
  s32 state2;
  u32 result2;
  void *handle;
  u32 result3;
  GenObj_rem_000ddc04_tmp6 *entry3;
  void *handle2;
  void *cursor;
  u32 offset;
  GenObj_rem_000ddc04_ptr2 *entry4;
  void *handle3;
  s32 steps;
  s32 step;
  float fvalue3;
  float fvalue4;
  s64 offset2;
  u8 *handle4;
  void *handle5;
  u32 time_bits;
  u32 cur_lo;
  s32 delta_t;
  u32 sum_lo;
  u32 sum_hi;
  u32 off4;
  u32 loop_i;
  u32 lim_u;
  u32 lim_cmp;
  u32 cur_u;
  if (value->f_154 != 0)
  {
    gen_callee_c432bf_fixc57b15_000f0be0(value->f_154);
  }
  offset2 = gen_callee_7c902f_000d5c70(value);
  cur_lo = (u32) offset2;
  delta_t = 0x32;
  steps = 1;
  time_bits = 1;
  if (object2 != 0)
  {
    steps = (s32) gt_fpu_bits(object2->f_c);
    time_bits = gt_fpu_bits(object2->f_c);
    delta_t = gt_fpu_trunc_w(GenMulF(object2->f_0, 3000.0f));
  }
  if (value->f_640 != 0)
  {
    delta_t = (((s32) cur_lo) - value->f_b8) * 3;
  }
  value->f_b8_s64 = offset2;
  gen_callee_a875ed_003304e0(((void *) value) + 0xf0);
  if ((value->f_640 == 0) || (value->f_5b9 != '\0'))
  {
    label_1:
    gen_callee_ab0440_000db220(value);

    gen_callee_24c8e8_000dd404(value);
    gen_callee_9d9ff0_000daf1c(value);
    handle4 = gen_callee_923582_000da874(value);
    if (handle4 != 0)
    {
      if (value->f_22 == '\0')
      {
        if (value->f_30 == 2)
        {
          if (value->f_1f != '\0')
            goto label_2;
          entry = (void *) GT_LOAD_P(void, value->f_630_ptr);
        }
        else
        {
          entry = (void *) GT_LOAD_P(void, value->f_630_ptr);
        }
      }
      else
      {
        label_2:
        gen_callee_55ddcb_000d376c(value, 0);

        entry = (void *) GT_LOAD_P(void, value->f_630_ptr);
      }
      if ((entry != 0) && ((entry3 = gen_callee_bb1455_000d5cc4(value), entry3 == 0)))
      {
        gen_callee_1991fb_000e3bec(entry);
      }
      handle4 = gen_callee_bbab29_000d5ccc(value);
      if (handle4 == 0)
      {
        gen_callee_385b68_000dd310(value);
        gen_callee_5bab3e_000cdf68(GT_LOAD_P(void, value->f_618_ptr), gt_ptr_from_u32((u32) delta_t));
        if (value->f_640 == 0)
        {
          label_3:
          fvalue4 = 0.016666668f;

          if (object2 != 0)
          {
            fvalue4 = GenDivF(object2->f_0, gt_fpu_cvt_s_w(steps));
          }
          if (0 < steps)
          {
            fvalue3 = 1000.0f;
            step = 0;
            do
            {
              delta_t = gt_fpu_trunc_w(GenMulF(GenMulF(fvalue4, gt_fpu_cvt_s_w(step)), fvalue3));
              sum_lo = ((u32) delta_t) + cur_lo;
              offset = (u32) (sum_lo < cur_lo);
              sum_hi = (offset + ((u32) (((u64) offset2) >> 0x20))) + ((u32) (delta_t >> 0x1f));
              GT_LOAD_FN(GenVfn_000ddc04_1, GT_LOAD_P(GenVt_000ddc04_obj1, ((GenObj_rem_000ddc04_obj1 *) GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148))->f_0)->f_14)(GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148), offset, sum_lo, sum_hi, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x148)))) + 0x0)))) + 0x14))));
              entry2 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
              if (entry2 != 0)
              {
                GT_LOAD_FN(GenVfn_000ddc04_10, GT_LOAD_P(GenVt_000ddc04_ptr3, entry2->f_0)->f_24)(entry2, offset, sum_lo, sum_hi, gen_func_000d8850, value);
              }
              GT_LOAD_FN(GenVfn_000ddc04_2, GT_LOAD_P(GenVt_000ddc04_obj1, ((GenObj_rem_000ddc04_obj1 *) GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148))->f_0)->f_18)(fvalue4, GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148), offset, sum_lo, sum_hi);
              if (value->f_5d0 != 0)
              {
                gen_callee_a875ed_003304e0(((void *) value) + 0x5e8);
                gen_callee_81e96c_003006b8(fvalue4, GT_LOAD_P(void, value->f_5d0_ptr));
                gen_callee_bdf83c_0033057c(((void *) value) + 0x5e8);
              }
              step = step + 1;
            }
            while (step != steps);
          }
          word = 1;
        }
        else
        {
          handle3 = gen_callee_fcf688_000d60bc(value);
          word = 0;
          if (handle3 != 0)
            goto label_3;
        }
        frame.f_60 = 0;
        off4 = 0;
        result3 = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, value->f_14));
        for (loop_i = 0; loop_i < gen_callee_7de2b6_000d5f80(value); loop_i = loop_i + 1U)
        {
          entry3 = (GenObj_rem_000ddc04_tmp6 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_c0)) + off4);
          gen_callee_u_000e4eb0(entry3, value->f_618, result3, value, loop_i);
          if (((entry3->f_c != 0) && (entry3->f_4 == 1)) && ((state2 = gen_callee_e3caa3_000e45e8(entry3), state2 != 0)))
          {
            if (entry3->f_1c == 0)
            {
              entry2 = (void *) GT_LOAD_P(void, entry3->f_c_ptr);
              if (entry2 == 0)
              {
                entry3 = (void *) GT_LOAD_P(void, value->f_640_ptr);
              }
              else
              {
                handle = (void *) GT_LOAD_FN(GenVfn_000ddc04_7, GT_LOAD_P(GenVt_000ddc04_ptr, entry2->f_0)->f_38)(entry2);
                result2 = GT_LOAD_FN(GenVfn_000ddc04_8, GT_LOAD_P(GenVt_000ddc04_ptr, entry2->f_0)->f_3c)(entry2);
                gen_callee_1e3c4d_000e3fa4(entry3, handle, result2);
                entry3 = (void *) GT_LOAD_P(void, value->f_640_ptr);
              }
            }
            else
            {
              entry3 = (void *) GT_LOAD_P(void, value->f_640_ptr);
            }
            if (entry3 != 0)
            {
              entry4 = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000ddc04_ptr2, value->f_644))) + (frame.f_60)));
              entry3 = (void *) GT_LOAD_FN(GenVfn_000ddc04_3, GT_LOAD_P(GenVt_000ddc04_obj1, ((GenObj_rem_000ddc04_obj1 *) GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148))->f_0)->f_78)(GT_LOAD_P(GenObj_rem_000ddc04_tmp6, value->f_148), gt_ptr_from_u32(loop_i), entry4);
              if ((entry3 != 0) && (value->f_38 == 900))
              {
                entry4->f_18 = entry4->f_0;
                entry4->f_1c = entry4->f_4;
                entry4->f_20 = entry4->f_8;
                entry4->f_24 = entry4->f_c;
                entry4->f_28 = entry4->f_10;
                entry4->f_2c = entry4->f_14;
                handle = gt_ptr_from_u32((u32) gen_callee_ca783a_000d6af4(value));
                GT_STORE_P(entry4->f_30_ptr1 , handle);
              }
            }
          }
          off4 = off4 + 0x2f8U;
          frame.f_60 = frame.f_60 + 0xd0;
        }

        entry2 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
        if (entry2 == 0)
        {
          entry2 = GT_LOAD_P(GenObj_rem_000ddc04_ptr, value->f_5cc);
        }
        else
        {
          GT_LOAD_FN(GenVfn_000ddc04_9, GT_LOAD_P(GenVt_000ddc04_ptr, entry2->f_0)->f_28)(entry2, object2);
          entry2 = GT_LOAD_P(GenObj_rem_000ddc04_ptr, value->f_5cc);
        }
        if (entry2 == 0)
        {
          handle3 = GT_LOAD_P(void, value->f_628);
        }
        else
        {
          GT_LOAD_FN(GenVfn_000ddc04_6, GT_LOAD_P(GenVt_000ddc04_ptr, entry2->f_0)->f_24)(entry2);
          handle3 = GT_LOAD_P(void, value->f_628);
        }
        if (handle3 == 0)
        {
          handle3 = (void *) GT_LOAD_P(void, value->f_630_ptr);
        }
        else
        {
          gen_callee_9adb56_000cc0b0(handle3, GT_LOAD_P(void, value->f_618_ptr));
          handle3 = (void *) GT_LOAD_P(void, value->f_630_ptr);
        }
        if (handle3 == 0)
        {
          handle3 = (void *) GT_LOAD_P(void, value->f_5c8_ptr);
        }
        else
        {
          gen_callee_96f8a9_000e37ac(handle3, value->f_618);
          handle3 = (void *) GT_LOAD_P(void, value->f_5c8_ptr);
        }
        if (handle3 == 0)
        {
          label_4:
          handle3 = GT_LOAD_P(void, value->f_594);

        }
        else
        {
          if (word)
          {
            handle3 = gen_callee_bbab29_000d5ccc(value);
            if (handle3 == 0)
            {
              entry2 = (void *) GT_LOAD_P(void, value->f_5c8_ptr);
            }
            else
            {
              if (value->f_44 == '\0')
              {
                handle3 = GT_LOAD_P(void, value->f_594);
                goto label_5;
              }
              entry2 = (void *) GT_LOAD_P(void, value->f_5c8_ptr);
            }
            GT_LOAD_FN(GenVfn_000ddc04_4, GT_LOAD_P(GenVt_000ddc04_ptr, entry2->f_0)->f_30)(entry2, value, object2);
            goto label_4;
          }
          handle3 = GT_LOAD_P(void, value->f_594);
        }
        label_5:
        if (handle3 != 0)
        {
          gen_callee_b61d4d_000e3698(handle3, value);
        }

        handle3 = gen_callee_fcf688_000d60bc(value);
        if (handle3 == 0)
        {
          state = value->f_24;
        }
        else
        {
          handle3 = gen_callee_7960cb_000d22fc(((void *) value) + 4);
          if (((handle3 == 0) || ((handle3 = gen_callee_7960cb_000d22fc(((void *) value) + 4), handle3 == ((void *) 4)))) || (value->f_30 != 2))
          {
            gen_callee_8827e0_000e5b90(value, 0, (u32) offset2, (u32) (((u64) offset2) >> 32));
            state = value->f_24;
          }
          else
          {
            gen_callee_389873_000e6900(value);
            state = value->f_24;
          }
        }
        if (state != '\0')
        {
          gen_callee_ddf0fb_000d38d8(value, 0);
          value->f_24 = 0;
        }
      }
      else
      {
        handle3 = 0;
        if (value->f_630 != 0)
        {
          handle3 = gen_callee_95ffc9_000e37b4(value->f_630);
        }
        handle4 = gen_callee_bb1455_000d5cc4(value);
        if (handle4 == 0)
        {
          if (handle3 == 0)
          {
            handle3 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
          }
          else
            if (value->f_5c8 == 0)
          {
            handle3 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
          }
          else
          {
            handle3 = gen_callee_fefa0d_00113918(value->f_5c8, 1);
            if ((handle3 == ((void *) 7)) || ((handle3 = gen_callee_fefa0d_00113918(value->f_5c8_u32, 1), handle3 == ((void *) 6))))
              goto label_6;
            GT_LOAD_FN(GenVfn_000ddc04_4, GT_LOAD_P(GenVt_000ddc04_obj2, ((GenObj_rem_000ddc04_obj2 *) GT_LOAD_P(void, value->f_5c8_ptr))->f_0)->f_30)(GT_LOAD_P(void, value->f_5c8_ptr), value, object2);
            handle3 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
          }
        }
        else
        {
          gen_callee_3f68fb_000d5dd0(value, object2);
          handle3 = (void *) GT_LOAD_P(void, value->f_14c_ptr);
        }
        if (handle3 != 0)
        {
          gen_callee_e186c1_000f5350(value->f_14c);
        }
      }
    }
  }
  else
  {
    gen_callee_051ada_000e1454(GT_LOAD_P(void, value->f_640_ptr), GT_LOAD_P(GenObj_rem_000ddc04_tmp, value->f_130), value->f_30_u32);
    gen_callee_e5454a_000dd808(value);
    if ((value->f_5bb != '\0') || (value->f_5b5 == '\0'))
      goto label_1;
    handle4 = gen_callee_12483d_000d9a18(value);
    GT_STORE_P(value->f_5b0 , handle4);
    if (handle4 == 0)
      goto label_1;
    value->f_5bc = 0;
    result = gen_callee_94f944_000e09ec(value->f_640_u32, handle4);
    entry = GT_LOAD_P(GenObj_rem_000ddc04_tmp, value->f_130);
    value->f_5bb = result;
    state2 = entry->f_34;
    if ((0 < state2) || ((state2 == 0) && (entry->f_30_u32 != 0)))
    {
      offset2 = offset2 + 1000;
      if ((((s32) (((u64) offset2) >> 0x20)) < state2) || ((((s32) (((u64) offset2) >> 0x20)) == state2) && (((u32) offset2) < entry->f_30_u32)))
      {
        entry->f_30 = offset2;
      }
    }
  }
  label_6:
  handle3 = gen_callee_fcf688_000d60bc(value);

  if (handle3 == 0)
    goto label_7;
  handle3 = gen_callee_bbab29_000d5ccc(value);
  if (handle3 == 0)
  {
    handle3 = GT_LOAD_P(void, value->f_38_ptr1);
  }
  else
  {
    if (value->f_44 == '\0')
      goto label_7;
    handle3 = GT_LOAD_P(void, value->f_38_ptr1);
  }
  cur_u = value->f_3c;
  lim_cmp = (u32) (value->f_38 + 1);
  value->f_38 = (s32) lim_cmp;
  if (cur_u == 0)
  {
    cur_u = value->f_40;
    label_8:
    state = value->f_45;

  }
  else
  {
    lim_u = value->f_40;
    if (lim_u != 0)
    {
      if (lim_u < cur_u)
      {
        cur_u = lim_u;
      }
      goto label_8;
    }
    state = value->f_45;
  }
  if (state == '\0')
  {
    if (cur_u == 0)
    {
      cur_u = value->f_4c;
    }
    else
      if (cur_u < lim_cmp)
    {
      if (GT_LOAD_P(void, value->f_134) != 0)
      {
        GT_LOAD_FN(GenVfn_000ddc04_5, GT_LOAD_P(GenVt_000ddc04_obj3, ((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134))->f_0)->f_ac)(((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134)));
      }
      value->f_45 = 1;
      label_9:
      cur_u = value->f_4c;

    }
    else
      if (lim_cmp == (cur_u - 0x3cU))
    {
      if (GT_LOAD_P(void, value->f_134) != 0)
      {
        GT_LOAD_FN(GenVfn_000ddc04_5, GT_LOAD_P(GenVt_000ddc04_obj3, ((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134))->f_0)->f_b0)(((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134)));
        goto label_9;
      }
      cur_u = value->f_4c;
    }
    else
    {
      cur_u = value->f_4c;
    }
  }
  else
  {
    cur_u = value->f_4c;
  }
  if (cur_u != 0)
  {
    if (value->f_14c == 0)
    {
      offset = value->f_48;
    }
    else
    {
      result3 = gen_callee_3cb2c2_000f4e10(value->f_14c);
      cur_u = value->f_4c;
      value->f_48 = result3;
      offset = value->f_48;
    }
    if ((cur_u < offset) && (value->f_50 == '\0'))
    {
      GT_LOAD_FN(GenVfn_000ddc04_5, GT_LOAD_P(GenVt_000ddc04_obj3, ((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134))->f_0)->f_b4)(((GenObj_rem_000ddc04_obj3 *) GT_LOAD_P(void, value->f_134)));
      value->f_50 = 1;
      if (value->f_14c != 0)
      {
        gen_callee_e186c1_000f5350(value->f_14c);
      }
    }
  }
  label_7:
  gen_callee_0a7fce_000dbf0c(value, time_bits, (u32) offset2, (u32) (((u64) offset2) >> 0x20), time_bits);

  if ((value->f_5bc == '\0') && (value->f_640 != 0))
  {
    gen_callee_f31d28_000da348(value);
  }
  gen_callee_bdf83c_0033057c(((GenObj_rem_arg0_b8354f *)(void *)(((u8 *)(value)) + (0xf0))));
  return;
}
