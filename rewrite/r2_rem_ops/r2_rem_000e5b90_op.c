/* GT PSP EBOOT 0x000e5b90 - leaf helper */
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

void r2_rem_000e5b90_op(GenObj_rem_arg0_7a1448 *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  (void) value3;
  (void) value4;
  GenFrame_000e5b90 frame;
  u16 word;
  u8 word2;
  s32 state;
  s32 offset;
  GenObj_rem_000e5b90_tmp3 *entry;
  s32 state2;
  u32 offset2;
  u16 *entry2;
  u32 result;
  u32 slot;
  GenFp_000e5b90_ptr2 word3;
  u32 state3;
  GenObj_rem_000e5b90_tmp8 *entry3;
  GenObj_rem_000e5b90_ptr3 *entry4;
  u32 offset3;
  GenObj_rem_000e5b90_tmp10 *entry5;
  GenObj_rem_000e5b90_tmp11 *entry6;
  GenObj_rem_000e5b90_tmp12 *entry7;
  u32 offset4;
  s32 state4;
  void *handle;
  float fvalue;
  u64 result2;
  s32 state5;
  u32 mode_v;
  u32 idx_i;
  u32 out_cnt;
  u32 lap_lim;
  u32 time_lim;
  void *cb_ptr;
  if (value->f_148 == 0)
  {
    return;
  }
  handle = ((void *) value) + 4;
  state = gen_callee_3d0141_000d0d9c(handle);
  if (state == 0)
  {
    gen_callee_914583_000e5a6c(value);
  }
  state5 = gen_callee_280018_000d6160(value);
  gen_callee_f3f7ce_000e5614(value);
  result2 = gen_callee_9e6b0f_000d6af4(value);
  offset = gen_callee_747a25_0036c2b4((s32) result2, (s32) (((u64) result2) >> 0x20), 60000, 0);
  mode_v = gen_callee_u_000d23d4(handle);
  out_cnt = 0;
  if (0 < state5)
  {
    idx_i = 0;
    entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    while (1)
    {
      word = *((u16 *) (void *) (((u8 *) entry3) + (idx_i * 2U)));
      entry3 = (GenObj_rem_000e5b90_tmp8 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0)) + (((u32) word) * 0x2f8U));
      if ((((((u8) entry3->f_55) == '\0') && (entry3->f_57 == '\0')) && (((u8) entry3->f_56) == '\0')) && (entry3->f_8b != '\0'))
      {
        *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (out_cnt * 2U))) = word;
        out_cnt = out_cnt + 1U;
      }
      idx_i = idx_i + 1U;
      if (((u32) state5) == idx_i)
        break;
      entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    }

  }
  entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
  if ((entry4 != 0) && (out_cnt != 0))
  {
    GT_LOAD_FN(GenVfn_000e5b90_6, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_60)(entry4, handle, value->f_13c_u32, out_cnt);
  }
  out_cnt = 0;
  if (0 < state5)
  {
    idx_i = 0;
    entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    while (1)
    {
      word = *((u16 *) (void *) (((u8 *) entry3) + (idx_i * 2U)));
      entry3 = (GenObj_rem_000e5b90_tmp8 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0)) + (((u32) word) * 0x2f8U));
      if ((((((u8) entry3->f_55) == '\0') && (entry3->f_57 == '\0')) && ((((u8) entry3->f_56) == '\0') && (((GT_LOAD_P(GenObj_rem_GenObjNest_000e5b90_1, value->f_618)->f_0 != '\0') && (entry3->f_1c == 0)) && (entry3->f_88 != '\0')))) && (entry3->f_89 == '\0'))
      {
        *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (out_cnt * 2U))) = word;
        out_cnt = out_cnt + 1U;
      }
      idx_i = idx_i + 1U;
      if (((u32) state5) == idx_i)
        break;
      entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    }

  }
  entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
  if ((entry4 != 0) && (out_cnt != 0))
  {
    GT_LOAD_FN(GenVfn_000e5b90_6, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_64)(entry4, handle, value->f_13c_u32, out_cnt);
  }
  out_cnt = 0;
  if (0 < state5)
  {
    idx_i = 0;
    entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    while (1)
    {
      word = *((u16 *) (void *) (((u8 *) entry3) + (idx_i * 2U)));
      entry3 = (GenObj_rem_000e5b90_tmp8 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0)) + (((u32) word) * 0x2f8U));
      if (((((u8) entry3->f_55) == '\0') && (entry3->f_57 == '\0')) && ((((u8) entry3->f_56) == '\0') && ((entry3->f_1c == 0) && (entry3->f_8a != '\0'))))
      {
        *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (out_cnt * 2U))) = word;
        out_cnt = out_cnt + 1U;
      }
      idx_i = idx_i + 1U;
      if (((u32) state5) == idx_i)
        break;
      entry3 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    }

    if ((out_cnt != 0) && ((entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr), entry4 != 0)))
    {
      GT_LOAD_FN(GenVfn_000e5b90_6, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_68)(entry4, handle, value->f_13c_u32, out_cnt);
    }
    idx_i = 0;
    frame.f_6c = 0;
    entry7 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    while (1)
    {
      word = *((u16 *) (void *) (((u8 *) entry7) + (idx_i * 2U)));
      entry7 = (GenObj_rem_000e5b90_tmp12 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0)) + (((u32) word) * 0x2f8U));
      if ((((((u8) entry7->f_55) == '\0') && (entry7->f_57 == '\0')) && (((u8) entry7->f_56) == '\0')) && (((entry7->f_64 != '\0') && (0 < entry7->f_5c)) && ((-2) < entry7->f_1fc)))
      {
        *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (((u32) frame.f_6c) * 2U))) = word;
        frame.f_6c = frame.f_6c + 1;
      }
      idx_i = idx_i + 1U;
      if (((u32) state5) == idx_i)
        break;
      entry7 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    }

    if (frame.f_6c != 0)
    {
      entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
      if (entry4 != 0)
      {
        GT_LOAD_FN(GenVfn_000e5b90_7, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_5c)(entry4, handle, value->f_13c_u32, (u32) frame.f_6c);
      }
      if (((value->f_640 != 0) && (value->f_27 != '\0')) && ((idx_i = 0, 0 < ((u32) frame.f_6c))))
      {
        entry3 = (void *) GT_LOAD_P(void, value->f_13c_ptr);
        while (1)
        {
          word = *((u16 *) (void *) (((u8 *) entry3) + (idx_i * 2U)));
          state3 = (u32) word;
          idx_i = idx_i + 1U;
          entry3 = (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + (state3 * 0x2f8));
          if (entry3->f_1c == 0)
          {
    entry2 = (u16 *) gen_callee_d9bd0f_000e0c08(GT_LOAD_P(void, value->f_640_ptr), state3);
    slot = entry3->f_60;
    entry2[0] = word;
    entry2[1] = (u16) entry3->f_40;
    *((s8 *) (entry2 + 2)) = (s8) slot;
    *((u8 *) entry2 + 5) = 0;
    result = gen_callee_e30e45_000cc9a8((void *) ((u8 *) entry3 + 0x30), slot);
    *((u32 *) ((u8 *) entry2 + slot * 4 + 16)) = result;
    fvalue = (float) GT_LOAD_FN(GenVfn_000e5b90_1, GT_LOAD_P(GenVt_000e5b90_obj1, ((GenObj_rem_000e5b90_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + state3 * 0x2f8 + 0xc)))))->f_0)->f_1c)(((GenObj_rem_000e5b90_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + state3 * 0x2f8 + 0xc))))));
    entry2[slot + 0x28] = (u16) gt_fpu_trunc_w(GenMulF(fvalue, 3.6f));
    *((u32 *) ((u8 *) entry2 + 0x70)) = entry3->f_170;
    result = value->f_84;
    *((u32 *) ((u8 *) entry2 + 0x78)) = value->f_80;
    *((u32 *) ((u8 *) entry2 + 0x7c)) = result;
    gen_callee_300d55_000e0bc8(GT_LOAD_P(void, value->f_640_ptr), state3);
          }
          if (((u32) frame.f_6c) == idx_i)
            break;
          entry3 = (void *) GT_LOAD_P(void, value->f_13c_ptr);
        }

      }
    }
  }
  lap_lim = (u32) gen_callee_e55017_000d1d98(handle);
  time_lim = (u32) gen_callee_43345a_000d1d88(handle);
  if (0 < state5)
  {
    idx_i = 0;
    frame.f_60 = 0;
    frame.f_70 = 0;
    frame.f_4c = 0;
    frame.f_50 = -1;
    frame.f_5c = -1;
    entry5 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    do
    {
      word = *((u16 *) (void *) (((u8 *) entry5) + (idx_i * 2U)));
      state3 = (u32) word;
      entry5 = (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0)) + (state3 * 0x2f8U));
      if (((((u8) entry5->f_55) == '\0') && (entry5->f_57 == '\0')) && (((u8) entry5->f_56) == '\0'))
      {
        state4 = (s32) frame.f_70;
        if (entry5->f_54 != '\0')
        {
          *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + ((s32) (((u32) frame.f_70) * 2U)))) = word;
          state2 = gen_callee_4ac5f8_000d2358(handle);
          state4 = (s32) (frame.f_70 + 1);
          if (((state2 == 1) || ((state2 = gen_callee_4ac5f8_000d2358(handle), state2 == 6))) && (entry5->f_44 == 1))
          {
            state2 = gen_callee_faf65e_000d72e4(value);
            if ((state2 < 0) || ((state2 = gen_callee_11a2c1_000d0fa8(handle), state2 < 0)))
            {
              if (((u32) frame.f_5c) == (-1))
              {
                frame.f_5c = frame.f_70;
              }
              frame.f_60 = frame.f_60 + 1;
            }
            else
            {
              offset2 = gen_callee_faf65e_000d72e4(value);
              if ((state3 == offset2) && ((entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr), entry4 != 0)))
              {
                GT_LOAD_FN(GenVfn_000e5b90_8, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_44)(entry4, handle, value->f_138, state5);
              }
            }
          }
          if (mode_v == 1U)
          {
            word2 = time_lim <= ((u32) offset);
            if (time_lim == 0)
            {
              state2 = value->f_134;
            }
            else
            {
              label_1:
              if (word2)
              {
                if (((u32) frame.f_50) != (-1))
                {
                  frame.f_70 = frame.f_50;
                }
                frame.f_4c = frame.f_4c + 1;
                gen_callee_50d1ac_000e4518(entry5, 1);
                state2 = value->f_134;
                frame.f_50 = frame.f_70;
              }
              else
              {
                state2 = value->f_134;
              }

            }
          }
          else
            if (mode_v == 0)
          {
            if (lap_lim != 0)
            {
              word2 = ((u32) entry5->f_44) == (lap_lim + 1U);
              goto label_1;
            }
            state2 = value->f_134;
          }
          else
          {
            state2 = value->f_134;
          }
          if ((state2 != 0) && ((state2 = gen_callee_cd3d92_000d2310(handle), state2 == 1)))
          {
            state2 = gen_callee_3d0141_000d0d9c(handle);
            if (state2 == 0)
            {
              GT_LOAD_FN(GenVfn_000e5b90_2, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_bc)(GT_LOAD_P(void, value->f_134_ptr), state3, state3);
            }
            else
            {
              state2 = entry5->f_1fc;
              if (state2 < 0)
              {
                if (state2 < (-1))
                {
                  GT_LOAD_FN(GenVfn_000e5b90_2, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_bc)(GT_LOAD_P(void, value->f_134_ptr), state3, 0xffffffff);
                }
              }
              else
              {
                GT_LOAD_FN(GenVfn_000e5b90_2, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_bc)(GT_LOAD_P(void, value->f_134_ptr), state3, state2);
                GT_LOAD_FN(GenVfn_000e5b90_4, GT_LOAD_P(GenVt_000e5b90_obj3, ((GenObj_rem_000e5b90_obj3 *) GT_LOAD_P(void, value->f_148_ptr))->f_0)->f_48)(GT_LOAD_P(void, value->f_148_ptr), state2);
              }
            }
          }
        }
        state2 = gen_callee_110870_000d6a84(value);
        frame.f_70 = state4;
        if (((state2 != 0) && ((entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr), entry4 != 0))) && (entry5->f_74 != entry5->f_70))
        {
          state4 = entry5->f_70;
          if (value->f_630 == 0)
          {
            state2 = entry5->f_74;
            label_2:
            entry5 = (GenObj_rem_000e5b90_tmp10 *) (void *) GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0);

          }
          else
          {
            state2 = entry5->f_74;
            if (state4 < state2)
            {
              gen_callee_aaed20_000e37d0(GT_LOAD_P(void, value->f_630_ptr), state3, *((u16 *) ((u8 *) GT_LOAD_P(void, value->f_138_ptr) + state2 * 2)));
              state4 = entry5->f_70;
              entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
              state2 = entry5->f_74;
              goto label_2;
            }
            (void) entry5;
          }
          GT_LOAD_FN(GenVfn_000e5b90_9, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_74)(entry4, handle, state3, state2, state4);
        }
      }
      idx_i = idx_i + 1U;
      if (((u32) state5) == idx_i)
        goto label_3;
      entry5 = (void *) GT_LOAD_P(void, value->f_138_ptr);
    }
    while (1);
  }
  frame.f_70 = 0;
  frame.f_4c = 0;
  frame.f_50 = -1;
  frame.f_5c = -1;
  frame.f_60 = 0;
  label_3:
  entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);

  if (entry4 != 0)
  {
    if (((frame.f_70 != 0) && ((GT_LOAD_FN(GenVfn_000e5b90_10, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_50)(entry4, handle, value->f_13c_u32, frame.f_70), value->f_640 != 0))) && ((value->f_27 != '\0') && ((idx_i = 0, 0 < ((u32) frame.f_70)))))
    {
      entry5 = (void *) GT_LOAD_P(void, value->f_13c_ptr);
      while (1)
      {
        word = *((u16 *) (void *) (((u8 *) entry5) + (idx_i * 2U)));
        state3 = (u32) word;
        idx_i = idx_i + 1U;
        entry5 = (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + (state3 * 0x2f8));
        if (entry5->f_1c == 0)
        {
          entry2 = (u16 *) gen_callee_d9bd0f_000e0c08(GT_LOAD_P(void, value->f_640_ptr), state3);
          slot = entry5->f_60_u32;
          entry2[0] = word;
          entry2[1] = (u16) entry5->f_40;
          *((s8 *) (entry2 + 2)) = (s8) slot;
          *((u8 *) entry2 + 5) = 1;
          result = gen_callee_e30e45_000cc9a8((void *) ((u8 *) entry5 + 0x30), slot);
          *((u32 *) ((u8 *) entry2 + slot * 4 + 16)) = result;
          fvalue = (float) GT_LOAD_FN(GenVfn_000e5b90_1, GT_LOAD_P(GenVt_000e5b90_obj1, ((GenObj_rem_000e5b90_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + state3 * 0x2f8 + 0xc)))))->f_0)->f_1c)(((GenObj_rem_000e5b90_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + state3 * 0x2f8 + 0xc))))));
          entry2[6] = 0;
          entry2[7] = 0;
          entry2[slot + 0x28] = (u16) gt_fpu_trunc_w(GenMulF(fvalue, 3.6f));
          *((u32 *) ((u8 *) entry2 + 8)) = entry5->f_a8;
          *((u32 *) ((u8 *) entry2 + 0x70)) = entry5->f_a0;
          result = value->f_84;
          *((u32 *) ((u8 *) entry2 + 0x78)) = value->f_80;
          *((u32 *) ((u8 *) entry2 + 0x7c)) = result;
          gen_callee_300d55_000e0bc8(GT_LOAD_P(void, value->f_640_ptr), state3);
        }
        if (((u32) frame.f_70) == idx_i)
          break;
        entry5 = (void *) GT_LOAD_P(void, value->f_13c_ptr);
      }

    }
    if (frame.f_60 != 0)
    {
      GT_LOAD_FN(GenVfn_000e5b90_3, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_44)(GT_LOAD_P(void, value->f_134_ptr), handle, (void *) ((u8 *) GT_LOAD_P(void, value->f_13c_ptr) + frame.f_5c * 2), frame.f_60);
    }
    if (0 < state5)
    {
      idx_i = 0;
      entry7 = (void *) GT_LOAD_P(void, value->f_138_ptr);
      while (1)
      {
        state3 = (u32) (*((u16 *) (void *) (((u8 *) entry7) + (idx_i * 2U))));
        entry6 = (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + (state3 * 0x2f8));
        state2 = entry6->f_84;
        if (state2 == 1)
        {
          gen_callee_80e281_000e4a44(entry6, 3);
          GT_LOAD_FN(GenVfn_000e5b90_4, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_9c)(GT_LOAD_P(void, value->f_134_ptr), state3);
        }
        else
          if (state2 == 3)
        {
          gen_callee_80e281_000e4a44(entry6, 4);
          GT_LOAD_FN(GenVfn_000e5b90_4, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_a0)(GT_LOAD_P(void, value->f_134_ptr), state3);
        }
        else
          if ((((u32) (state2 - 5)) < 2) && (entry6->f_57 == '\0'))
        {
          gen_callee_80e281_000e4a44(entry6, 7);
          GT_LOAD_FN(GenVfn_000e5b90_4, GT_LOAD_P(GenVt_000e5b90_obj2, ((GenObj_rem_000e5b90_obj2 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_a4)(GT_LOAD_P(void, value->f_134_ptr), state3);
        }
        idx_i = idx_i + 1U;
        if (((u32) state5) == idx_i)
          break;
        entry7 = (void *) GT_LOAD_P(void, value->f_138_ptr);
      }

    }
  }
  if (mode_v == 1U)
  {
    if (((time_lim == 0) || (value->f_134 == 0)) || (((u32) offset) < time_lim))
      goto label_4;
    offset = gen_callee_777c19_000d0c34(handle);
    if (offset != 0)
    {
      frame.f_4c = 0;
      offset = 0;
      if (state5 < 1)
        goto label_4;
      entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
      while (1)
      {
        word = *((u16 *) ((u8 *) entry + (offset * 2)));
        offset = offset + 1;
        entry = (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + (((u32) word) * 0x2f8));
        if (((u8) entry->f_55) == '\0')
        {
          *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (((u32) frame.f_4c) * 2U))) = word;
          frame.f_4c = frame.f_4c + 1;
          gen_callee_50d1ac_000e4518(entry, 0);
        }
        if (state5 == offset)
          break;
        entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
      }

      frame.f_50 = 0;
    }
    if (frame.f_4c == 0)
      goto label_4;
    entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
    cb_ptr = ((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (frame.f_50 * 2);
    word3 = GT_LOAD_FN(GenVfn_000e5b90_5, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_6c);
  }
  else
  {
    if (mode_v == 3U)
    {
      entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
      if (entry4 != 0)
      {
        GT_LOAD_FN(GenVfn_000e5b90_5, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_a8)(entry4, handle, GT_LOAD_P(void, value->f_138_ptr), state5, 0, 1);
      }
      goto label_4;
    }
    if ((mode_v != 0) || (frame.f_4c == 0))
      goto label_4;
    entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
    cb_ptr = ((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (frame.f_50 * 2);
    word3 = GT_LOAD_FN(GenVfn_000e5b90_5, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_a8);
  }
  (*word3)(entry4, handle, cb_ptr, frame.f_4c, 0, 1);
  label_4:
  state3 = gen_callee_7b9fe7_000d1d34(handle);

  if ((-1) < (((s32) state3) >> 0x1f))
  {
    offset2 = (u32) (((u64) state3) * 60000);
    offset = 0;
    if (0 < state5)
    {
      idx_i = 0;
      entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
      while (1)
      {
        word = *((u16 *) (void *) (((u8 *) entry) + (idx_i * 2U)));
        entry = (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000e5b90_tmp3, value->f_c0) + (((u32) word) * 0x2f8));
        idx_i = idx_i + 1U;
        if (((u8) entry->f_55) == '\0')
        {
          result2 = gen_callee_7cdd31_000e455c(entry, 0, value3, value4);
          offset3 = (u32) (offset2 < (offset2 - ((u32) result2)));
          offset4 = (((s32) ((((u64) state3) * 60000) >> 0x20)) + ((((s32) state3) >> 0x1f) * 60000)) - ((s32) (((u64) result2) >> 0x20));
          if ((((s32) (offset4 - offset3)) < 1) && ((offset4 != offset3) || (offset2 == ((u32) result2))))
          {
            *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_13c_ptr)) + (((u32) offset) * 2U))) = word;
            offset = offset + 1;
            gen_callee_50d1ac_000e4518(entry, 0);
          }
        }
        if (((u32) state5) == idx_i)
          break;
        entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
      }

    }
    entry4 = (void *) GT_LOAD_P(void, value->f_134_ptr);
    if ((entry4 != 0) && (offset != 0))
    {
      GT_LOAD_FN(GenVfn_000e5b90_5, GT_LOAD_P(GenVt_000e5b90_ptr3, entry4->f_0)->f_6c)(entry4, handle, GT_LOAD_P(void, value->f_13c_ptr), offset, 0, 1);
      return;
    }
  }
  return;
}
