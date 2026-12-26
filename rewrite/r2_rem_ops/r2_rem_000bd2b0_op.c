/* GT PSP EBOOT 0x000bd2b0 - leaf helper */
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

void r2_rem_000bd2b0_op(float fvalue, float fvalue2, GenObj_rem_arg2_25d576 *object3, GenObj_rem_arg3_da2241 *value4, s8 value5)
{
  GenFrame_000bd2b0 frame;
  u8 state;
  u8 offset;
  u8 word;
  u16 state2;
  float *handle;
  GenObj_rem_000bd2b0_tmp *entry;
  GenObj_rem_000bd2b0_ptr *entry2;
  GenObj_rem_000bd2b0_tmp2 *entry3;
  u32 state3;
  GenObj_rem_000bd2b0_tmp4 *entry4;
  u32 save2;
  s8 state4;
  s8 state5;
  s16 offset2;
  float fvalue3;
  GenObj_rem_000bd2b0_ptr2 *entry5;
  void *handle2;
  GenObj_rem_000bd2b0_tmp7 *entry6;
  GenObj_rem_000bd2b0_ptr3 *entry7;
  GenObj_rem_000bd2b0_tmp8 *entry8;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  s32 save;
  float fvalue11;
  s32 result;
  s32 seg_i;
  u32 off_a;
  u32 off_b;
  u32 woff;
  s32 wi;
  s32 rank_i;
  entry7 = ((void *) object3) + 4;
  entry6 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp7, object3->f_24);
  entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_18);
  if (value4->f_c == 1)
  {
    if (value4->f_10 == 1)
    {
      entry6->f_2c = GenBitsF32((u32) 0x3db851ec);
      state5 = entry6->f_10;
    }
    else
    {
      state5 = entry6->f_10;
    }
    entry6->f_14 = 0;
    if (state5 == '\x04')
    {
      fvalue10 = 6.9444447f;
      state4 = ((u8) entry6->f_f);
      state5 = '\x03';
      entry6->f_14 = 1;
      fvalue5 = 6.9444447f;
      label_1:
      if (state4 != '\x02')
      {
        state = entry6->f_6e;
        goto label_2;
      }

      label_3:
      gen_callee_499f5c_000ba83c(fvalue10, -0.5f, object3);

      entry6->f_16_u16 = 0;
      label_4:
      fvalue8 = entry6->f_28;

    }
    else
    {
      if (state5 == '\x03')
      {
        entry5 = (void *) GT_LOAD_P(void, object3->f_1c_ptr);
        fvalue8 = (float) GT_LOAD_FN(GenVfn_000bd2b0_2, GT_LOAD_P(GenVt_000bd2b0_ptr2, entry5->f_0)->f_14)(entry5, value4, gt_ptr_from_u32(value5), fvalue, fvalue2);
        handle = gen_callee_6e8e86_000db13c(object3->f_c, object3->f_10);
        fvalue10 = *handle;
        if (fvalue10 < GenMulF(fvalue8, 0.5f))
        {
          fvalue10 = GenAddF(fvalue10, fvalue8);
        }
        entry3 = (void *) GT_LOAD_FN(GenVfn_000bd2b0_3, GT_LOAD_P(GenVt_000bd2b0_ptr2, entry5->f_0)->f_3c)(entry5, &frame.f_68);
        if (entry3 == 0)
        {
          frame.f_68 = 0.0f;
          frame.f_60 = 0.0f;
          frame.f_64 = 0.0f;
        }
        else
        {
          GT_LOAD_FN(GenVfn_000bd2b0_4, GT_LOAD_P(GenVt_000bd2b0_ptr2, entry5->f_0)->f_34)(entry5, &frame.f_64);
          GT_LOAD_FN(GenVfn_000bd2b0_4, GT_LOAD_P(GenVt_000bd2b0_ptr2, entry5->f_0)->f_38)(entry5, &frame.f_60);
        }
        fvalue8 = gen_fdata_004df04c;
        if (frame.f_64 <= fvalue10)
        {
          if (GenAddF(GenMulF(frame.f_60, 0.6f), GenMulF(frame.f_64, 0.4f)) <= fvalue10)
          {
            if (fvalue10 < frame.f_68)
            {
              fvalue10 = GenAddF(entry8->f_38, gen_fdata_004df04c);
              entry6->f_14 = 1;
              state5 = '\x01';
              if (entry6->f_18 < fvalue10)
              {
                state5 = ((u8) entry6->f_12);
                entry6->f_14 = 0;
                fvalue10 = entry6->f_18;
              }
              fvalue5 = entry6->f_1c;
              fvalue8 = GenAddF(fvalue8, entry8->f_38);
              state4 = ((u8) entry6->f_f);
              if (fvalue8 <= fvalue5)
              {
                fvalue5 = fvalue8;
              }
            }
            else
            {
              fvalue10 = entry6->f_18;
              state5 = ((u8) entry6->f_12);
              state4 = ((u8) entry6->f_f);
              fvalue5 = entry6->f_1c;
            }
            goto label_1;
          }
          fvalue10 = entry6->f_18;
        }
        else
        {
          fvalue10 = entry6->f_18;
        }
        state5 = ((u8) entry6->f_12);
        state4 = ((u8) entry6->f_f);
        fvalue5 = entry6->f_1c;
        goto label_1;
      }
      fvalue10 = entry6->f_18;
      fvalue5 = entry6->f_1c;
      state5 = ((u8) entry6->f_12);
      if (entry6->f_51 == (-1))
      {
        label_5:
        state4 = ((u8) entry6->f_f);

      }
      else
        if (entry6->f_c < 0x78)
      {
        if (value5 == '\0')
        {
          entry3 = gen_callee_748d3e_000ae9fc(object3->f_0, entry6->f_51);
          fvalue8 = 0.0f;
          if (entry3 != 0)
          {
            fvalue8 = GT_LOAD_P(GenObj_rem_GenObjNest_000bd2b0_1, entry3->f_c)->f_6c4;
          }
          if (entry6->f_96 == '\0')
          {
            if (0.5f < value4->f_14)
            {
              fvalue8 = GenSubF(fvalue8, 2.777778f);
            }
            else
            {
              fvalue8 = GenSubF(fvalue8, 1.388889f);
            }
          }
          else
          {
            fvalue8 = GenSubF(fvalue8, 5.555556f);
          }
          if (fvalue8 < 8.333334f)
          {
            fvalue8 = 8.333334f;
          }
          state5 = '\x04';
          if (fvalue8 < fvalue5)
          {
            fvalue5 = fvalue8;
          }
          goto label_5;
        }
        state4 = ((u8) entry6->f_f);
      }
      else
      {
        state4 = ((u8) entry6->f_f);
      }
      if (state4 == '\x02')
      {
        fvalue10 = 13.888889f;
        state4 = '\x02';
        if (1.3962634f <= GenAbsF(value4->f_8))
        {
          fvalue10 = 5.555556f;
        }
        goto label_1;
      }
      state = entry6->f_6e;
      if ((0x3b < state) && (22.222223f < fvalue10))
      {
        fvalue10 = 22.222223f;
      }
      label_2:
      if (0x3b < state)
        goto label_3;

      switch (state5)
      {
        case '\0':
          entry6->f_28 = GenBitsF32((u32) 0x3f800000);
          entry6->f_16_u16 = 0;
          gen_callee_6743c4_000c10b8(frame.f_5c, object3->f_1c, entry6->f_10_u8);
          if (entry6->f_11_u8 != 0)
        {
          frame.f_5c[0] = (u32) entry6->f_11_u8;
        }
          entry2 = gen_callee_b991ae_000c10c4(frame.f_5c, frame.f_5c[0] - 1);
          if (entry2->f_0 == '\0')
        {
          state2 = entry6->f_16_u16;
          if ('\0' < entry2->f_1)
          {
            entry6->f_95 = entry2->f_1;
          }
        }
        else
        {
          state2 = entry6->f_16_u16;
        }
          break;

        case '\x01':

        case '\x02':
          fvalue6 = value4->f_8;
          fvalue8 = 0.0f;
          if (fvalue6 < 0.0f)
        {
          fvalue6 = GenNegF(fvalue6);
        }
          fvalue4 = entry8->f_50;
          fvalue9 = fvalue10;
          if ((((fvalue6 < fvalue4) && ((fvalue4 = GenDivF(GenSubF(fvalue4, fvalue6), fvalue4), 0.0f < fvalue4))) && (entry6->f_11 != '\0')) && ((fvalue10 < fvalue5) && (value4->f_18 == 0)))
        {
          gen_callee_4aac8e_000c10b8(frame.f_5c, object3->f_1c, entry6->f_10_u8);
          state3 = (u32) entry6->f_11_u8;
          if (frame.f_5c[0] == state3)
          {
            state3 = 0;
          }
          fvalue3 = GenBitsF32((u32) gen_callee_7748a1_000c1324(frame.f_5c, state3));
          entry3 = gen_callee_b991ae_000c10c4(frame.f_5c, (s32) gt_fpu_bits(fvalue3));
          fvalue6 = entry3->f_14;
          seg_i = ((s32) entry6->f_11_u8) - 1;
          if (seg_i < 0)
          {
            seg_i = seg_i + frame.f_5c[0];
          }
          fvalue3 = GenBitsF32((u32) gen_callee_s_000c12a0(frame.f_5c, seg_i));
          entry3 = gen_callee_b991ae_000c10c4(frame.f_5c, (s32) gt_fpu_bits(fvalue3));
          fvalue11 = entry3->f_14;
          if (fvalue6 < fvalue11)
          {
            fvalue7 = (float) GT_LOAD_FN(GenVfn_000bd2b0_1, GT_LOAD_P(GenVt_000bd2b0_obj1, ((GenObj_rem_000bd2b0_obj1 *) ((void *) GT_LOAD_P(void, object3->f_1c_ptr)))->f_0)->f_14)(((GenObj_rem_000bd2b0_obj1 *) ((void *) GT_LOAD_P(void, object3->f_1c_ptr))));
            fvalue6 = GenAddF(fvalue6, fvalue7);
          }
          if ((fvalue11 < fvalue6) && ((handle = gen_callee_6e8e86_000db13c(object3->f_c, object3->f_10), fvalue11 <= (*handle))))
          {
            handle = gen_callee_6e8e86_000db13c(object3->f_c, object3->f_10);
            fvalue9 = 0.3f;
            fvalue6 = GenDivF(GenSubF(*handle, fvalue11), GenSubF(fvalue6, fvalue11));
            if (fvalue6 <= 1.0f)
            {
              if (0.7f <= fvalue6)
              {
                fvalue9 = GenSubF(fvalue6, 0.7f);
                goto label_6;
              }
            }
            else
            {
              label_6:
              fvalue8 = GenDivF(fvalue9, 0.3f);

            }
            fvalue9 = GenAddF(fvalue10, GenMulF(GenMulF(fvalue8, fvalue4), GenSubF(fvalue5, fvalue10)));
          }
        }
          entry3 = gen_callee_6e8e86_000db13c(object3->f_c, object3->f_10);
          if (entry3->f_54 == 0)
        {
          entry3 = (void *) GT_LOAD_P(void, value4->f_18_ptr);
          if (((s32) ((u32) entry6->f_16_u16)) < entry8->f_3c)
            goto label_7;
          if (entry3 != 0)
            goto label_8;
          fvalue9 = GenAddF(fvalue9, entry8->f_30);
          if (entry8->f_4c != '\0')
          {
            fvalue8 = value4->f_8;
            if (fvalue8 < 0.0f)
            {
              fvalue8 = GenNegF(fvalue8);
            }
            fvalue5 = entry8->f_50;
            fvalue6 = GenSubF(fvalue9, fvalue10);
            if (fvalue8 < fvalue5)
            {
              fvalue9 = GenAddF(fvalue9, GenDivF(GenMulF(entry8->f_54, GenSubF(fvalue5, fvalue8)), fvalue5));
              goto label_9;
            }
            goto label_10;
          }
          label_9:
          fvalue6 = GenSubF(fvalue9, fvalue10);

        }
        else
        {
          entry3 = (void *) GT_LOAD_P(void, value4->f_18_ptr);
          label_7:
          fvalue6 = GenSubF(fvalue9, fvalue10);

          if (entry3 != 0)
          {
            label_8:
            fvalue9 = GenMulF(fvalue9, 0.95f);

            goto label_9;
          }
        }
          label_10:
        if ((0.0f < fvalue6) && (entry8->f_97 != '\0'))
        {
          entry3 = gen_callee_a541f7_000ae9fc(fvalue9, object3->f_0, object3->f_10);
          handle2 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
          fvalue4 = 0.0f;
          state3 = (u32) (entry3->f_3fc != '\x01');
          off_a = state3 * 0x230U;
          entry4 = (GenObj_rem_000bd2b0_tmp4 *) (void *) (((u8 *) handle2) + off_a + 0x70U);
          fvalue8 = GenMulF(entry4->f_58, entry4->f_68);
          off_b = ((state3 * 2U) + 1U) * 0x118U;
          entry = (GenObj_rem_000bd2b0_tmp *) (void *) (((u8 *) handle2) + off_b + 0x70U);
          fvalue5 = GenMulF(entry->f_58, entry->f_68);
          if (0.0f < fvalue8)
          {
            fvalue4 = GenDivF(GenAbsF(*((float *) (void *) (((u8 *) handle2) + off_a + 0xe4U))), fvalue8);
          }
          fvalue8 = 0.0f;
          if (0.0f < fvalue5)
          {
            fvalue8 = GenDivF(GenAbsF(*((float *) (void *) (((u8 *) handle2) + off_b + 0xe4U))), fvalue5);
          }
          entry3 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp2, object3->f_14);
          fvalue8 = GenAddF(GenMulF(GenAddF(fvalue4, fvalue8), -0.5f), 1.0f);
          if (fvalue8 < entry3->f_258)
          {
            fvalue5 = (float) gen_callee_98b763_001428c0(GenDivF(gt_fpu_cvt_s_w((s32) (entry8->f_97_u8 - 1)), 100.0f), ((void *) entry3) + 0x240);
            fvalue9 = GenAddF(fvalue10, GenMulF(fvalue6, GenMulF(fvalue5, GenAddF(fvalue5, GenMulF(GenDivF(fvalue8, entry3->f_258), GenMulF(GenSubF(fvalue5, 1.0f), -2.0f))))));
          }
        }

          gen_callee_499f5c_000ba83c(fvalue9, -0.5f, object3);
          if (entry6->f_96 == '\0')
        {
          fvalue8 = 0.0f;
          woff = 0x70U;
          wi = 0;
          do
          {
            entry = (GenObj_rem_000bd2b0_tmp *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8)) + woff);
            woff = woff + 0x118U;
            handle = gen_callee_ps_0013e68c(GT_LOAD_P(GenObj_rem_GenObjNest_000bd2b0_3, entry7->f_0), wi, entry->f_e9);
            fvalue8 = GenAddF(fvalue8, *handle);
            wi = wi + 1;
          }
          while (wi != 4);
          fvalue8 = GenDivF(GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8)->f_720, GenMulF(fvalue8, 0.25f));
          if (fvalue8 < 0.0f)
          {
            fvalue8 = GenNegF(fvalue8);
          }
          if (0.9f < fvalue8)
          {
            entry6->f_96_u8 = 5;
          }
          else
          {
            if (fvalue8 <= 0.5f)
            {
              offset2 = entry6->f_16;
              goto label_11;
            }
            if (state5 == '\x01')
            {
              entry6->f_96_u8 = 4;
            }
            else
            {
              entry6->f_96_u8 = 3;
            }
          }
          offset2 = entry6->f_16;
        }
        else
        {
          offset2 = entry6->f_16;
        }
          label_11:
        state2 = offset2 + 1;

          entry6->f_16_u16 = state2;
          break;

        case '\x03':
          gen_callee_499f5c_000ba83c(fvalue5, -2.0f, object3);
          state2 = 0;
          entry6->f_16_u16 = 0;
          break;

        case '\x04':
          gen_callee_499f5c_000ba83c(fvalue5, -1.0f, object3);
          state2 = entry6->f_16 + 1;
          entry6->f_16_u16 = state2;
          break;

        default:
          state2 = entry6->f_16_u16;

      }

      if (6000 < state2)
      {
        entry6->f_16_u16 = 6000;
        goto label_4;
      }
      fvalue8 = entry6->f_28;
    }
    entry6->f_28 = GenMulF(fvalue8, fvalue);
    if (entry8->f_97_u8 == 0)
    {
      state5 = ((u8) entry6->f_f);
    }
    else
    {
      fvalue3 = gen_callee_eb9138_001428c0(GenDivF(gt_fpu_cvt_s_w((s32) (entry8->f_97_u8 - 1)), 100.0f), ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000bd2b0_tmp2, object3->f_14))) + (0x24c))));
      entry6->f_a8 = fvalue3;
      state5 = ((u8) entry6->f_f);
    }
    if (state5 == '\0')
    {
      if (entry6->f_6d == '\0')
      {
        if (entry6->f_20 == 0.0f)
        {
          if (entry6->f_96 == '\0')
          {
            save = entry6->f_8;
          }
          else
            if (((u8) (entry6->f_10 - 3U)) < 2)
          {
            save = entry6->f_8;
          }
          else
          {
            state3 = gen_callee_f611cc_000c0a08(object3);
            fvalue8 = 10.0f;
            if (state3 == 0)
            {
              state5 = ((u8) entry6->f_12);
            }
            else
            {
              fvalue8 = GenAddF(GenMulF(GenMulF((float) state3, 0.01f), 10.0f), 10.0f);
              state5 = ((u8) entry6->f_12);
            }
            if (state5 == '\x02')
            {
              if (entry6->f_5c < 5.0f)
              {
                if (((s32) ((u32) entry6->f_4b)) < gt_fpu_trunc_w(GenAddF(fvalue8, GenMulF(entry6->f_5c, 30.0f))))
                {
                  save = entry6->f_8;
                }
                else
                {
                  fvalue3 = GenBitsF32((u32) 6);
                  if ((entry6->f_10 == '\x01') || ((fvalue3 = GenBitsF32((u32) 2), entry6->f_10 == '\x06')))
                    goto label_12;
                  label_13:
                  save = entry6->f_8;

                }
              }
              else
              {
                save = entry6->f_8;
              }
            }
            else
              if (state5 == '\x01')
            {
              if (entry6->f_58 < 5.0f)
              {
                if (gt_fpu_trunc_w(GenAddF(fvalue8, GenMulF(entry6->f_58, 30.0f))) <= ((s32) ((u32) entry6->f_4a)))
                {
                  fvalue3 = GenBitsF32((u32) 6);
                  if (entry6->f_10 != '\x02')
                  {
                    if (entry6->f_10 != '\x06')
                    {
                      save = entry6->f_8;
                      goto label_14;
                    }
                    fvalue3 = GenBitsF32((u32) 1);
                  }
                  label_12:
                  gen_callee_284712_000bb978(gt_fpu_bits(fvalue3), 0, object3);

                  goto label_13;
                }
                save = entry6->f_8;
              }
              else
              {
                save = entry6->f_8;
              }
            }
            else
            {
              save = entry6->f_8;
            }
          }
        }
        else
        {
          save = entry6->f_8;
        }
      }
      else
      {
        save = entry6->f_8;
      }
    }
    else
    {
      save = entry6->f_8;
    }
    label_14:
    rank_i = gen_callee_3bbdf4_000d61c8(object3->f_c, object3->f_10);

    if ((((rank_i + 1) * 100) + 5000) < (save / 3))
    {
      gen_callee_7845b1_000bba4c(object3, value5);
    }
  }
  else
  {
    if (value4->f_c == (-1))
    {
      entry6->f_3a = 1;
      entry6->f_28 = GenBitsF32((u32) 0x3f800000);
    }
    else
    {
      entry6->f_28 = GenBitsF32((u32) 0);
    }
    if (value4->f_10 == 0)
    {
      entry6->f_2c = GenBitsF32((u32) 0);
    }
    else
    {
      entry6->f_2c = GenBitsF32((u32) 0x3f800000);
    }
    entry6->f_16_u16 = 0;
  }
  if (0.0f < fvalue2)
  {
    if (GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8)->f_5f8_u8 < 2)
    {
      state5 = entry6->f_a5;
    }
    else
    {
      fvalue8 = GenSubF(1.0f, GenMulF(GenSubF(fvalue2, 1.0f), entry8->f_18));
      if (fvalue8 < 0.0f)
      {
        fvalue8 = 0.0f;
      }
      entry6->f_28 = GenMulF(fvalue8, entry6->f_28);
      fvalue8 = GenAddF(GenMulF(GenSubF(fvalue2, 1.0f), entry8->f_1c), entry6->f_2c);
      entry6->f_2c = fvalue8;
      if (1.0f < fvalue8)
      {
        entry6->f_2c = GenBitsF32((u32) 0x3f800000);
      }
      state5 = entry6->f_a5;
    }
  }
  else
  {
    state5 = entry6->f_a5;
  }
  if (state5 == '\x05')
  {
    state = entry6->f_a7;
    fvalue8 = 22.222223f;
    if (state != 0xff)
    {
      fvalue8 = GenMulF((float) state, 0.2777778f);
      offset = entry6->f_52;
    }
    else
    {
      offset = entry6->f_52;
    }
    fvalue10 = 1.0f;
    if (offset != 0)
    {
      if ((state == 0xff) && ((fvalue8 = GenSubF(GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8)->f_6c4, 0.2777778f), offset < 0x1e)))
      {
        fvalue10 = GenMulF((float) offset, 0.033366665f);
      }
      entry6->f_52 = offset - 1;
    }
    fvalue8 = (float) gen_callee_314836_000b8b80(fvalue8, entry7, 0);
    if (GenMulF(fvalue10, fvalue8) < entry6->f_28)
    {
      entry6->f_28 = GenMulF(fvalue10, fvalue8);
    }
  }
  else
    if ((state5 == '\x06') || (entry6->f_6f != '\0'))
  {
    gen_callee_05f855_000b90c4(0.0f, object3);
  }
  result = gen_callee_1277c9_000ada0c(object3->f_0);
  if (1U < (((u32) result) - 2U))
  {
    return;
  }
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000bd2b0_3, entry7->f_0)->f_270 != '\0')
  {
    return;
  }
  if (value4->f_1c == 0)
  {
    state2 = entry6->f_2;
    goto label_15;
  }
  state2 = entry6->f_2;
  if (value4->f_c != 1)
    goto label_15;
  entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
  fvalue8 = entry8->f_2dc;
  if (entry8->f_3f4 <= fvalue8)
  {
    fvalue8 = entry8->f_3f4;
  }
  frame.f_6c = entry8->f_704;
  frame.f_70 = entry8->f_6d8;
  fvalue10 = (float) gen_callee_f0b7fc_0013860c(&frame.f_6c, &frame.f_70);
  if (((-0.4f) <= fvalue8) || (GenAbsF(fvalue10) <= 0.17453292f))
  {
    if (((s32) (((u32) state2) << 0x17)) < 0)
    {
      entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
      goto label_16;
    }
    fvalue10 = entry6->f_28;
    word = 0;
  }
  else
  {
    entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
    label_16:
    if (((fvalue8 < (-0.05f)) || (0.2617994f <= GenAbsF(fvalue10))) || ((word = 0, GenMulF(entry8->f_520, entry8->f_6f8) < 0.0f)))
    {
      fvalue10 = entry6->f_28;
      if (fvalue8 < (-0.4f))
      {
        fvalue10 = GenSubF(fvalue10, GenSubF(-0.4f, fvalue8));
        entry6->f_28 = fvalue10;
        entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
      }
      fvalue8 = GenAbsF(GenMulF(GenAddF(entry8->f_2c4, entry8->f_3dc), 0.5f));
      if (0.17453292f < fvalue8)
      {
        fvalue10 = GenSubF(fvalue10, GenDivF(GenSubF(fvalue8, 0.17453292f), 0.08726646f));
        entry6->f_28 = fvalue10;
        entry8 = GT_LOAD_P(GenObj_rem_000bd2b0_tmp8, object3->f_8);
        fvalue8 = entry8->f_520;
      }
      else
      {
        fvalue8 = entry8->f_520;
      }
      fvalue5 = entry8->f_6f8;
      word = 1;
      if (GenMulF(fvalue5, fvalue8) < 0.0f)
      {
        if (fvalue5 < 0.0f)
        {
          fvalue5 = GenNegF(fvalue5);
        }
        word = 1;
        if (0.0f < GenSubF(fvalue5, 0.08726646f))
        {
          fvalue10 = GenSubF(fvalue10, GenDivF(GenSubF(fvalue5, 0.08726646f), 0.17453292f));
          entry6->f_28 = fvalue10;
        }
      }
    }
    else
    {
      fvalue10 = entry6->f_28;
    }

  }
  if (1.0f < fvalue10)
  {
    fvalue10 = 1.0f;
    entry6->f_28 = GenBitsF32((u32) 0x3f800000);
  }
  if (fvalue10 < 0.0f)
  {
    entry6->f_28 = GenBitsF32((u32) 0);
  }
  state2 = entry6->f_2;
  if (word)
  {
    entry6->f_2 = state2 | 0x100;
    return;
  }
  label_15:
  entry6->f_2 = state2 & 0xfeff;

  return;
}
